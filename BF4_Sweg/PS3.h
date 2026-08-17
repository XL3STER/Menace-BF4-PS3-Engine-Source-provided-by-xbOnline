#include <cellstatus.h>
#include <sys/prx.h>
#include <sys/ppu_thread.h>
#include <sys/memory.h>
#include <sys/timer.h>
#include <sys/process.h>

typedef unsigned int uint;
typedef unsigned char BYTE;

int(*Printf)(const char* format, ...);
int(*SPrintf)(char *out, const char *fmt, ...);
int(*VSPrintf)(char *out, const char *fmt, ...);
void *(*sys_malloc)(size_t size);

int stub_0[2] = { 0x00F0B7D4, 0x1A7B4F0 };
int(*_snprintf)(char *out, size_t size, const char *format, ...) = (int(*)(char*, size_t, const char*, ...))&stub_0;

void Sleep(int msecs)
{
	sys_timer_usleep(msecs * 1000);
}

struct opd_s
{
	int sub;
	int toc;
};

int write_process(void* destination, const void* source, size_t size)
{
	system_call_4(905, (uint64_t)sys_process_getpid(), (uint64_t)destination, size, (uint64_t)source);
	return_to_user_prog(int);
}

int Memcpy(void* destination, const void* source, size_t size) {
	system_call_4(905, (uint64_t)sys_process_getpid(), (uint64_t)destination, size, (uint64_t)source);
	__dcbst(destination);
	__sync();
	__isync();
	return_to_user_prog(int);
}

template<typename T>
T read(int address)
{
	return *(T*)(address);
}

double _cos(double x)
{
	double t = -x*x / 2;
	double sum = 1 + t;
	for (int i = 2; i<20; ++i)
	{
		t *= -x*x / (2 * i*(2 * i - 1));
		sum += t;
	}
	return sum;
}
double _sin(double x)
{
	double term = x;
	double sum = x;
	for (int n = 1; n<10; ++n)
	{
		term *= x*x / (2 * n * (2 * n + 1));
		sum += n % 2 ? -term : term;
	}
	return sum;
}

int MakeBL(int F, int T)
{
	if (F > T)
		return 0x4C000000 - (F - T) + 1;
	else if (F < T)
		return T - F + 0x48000000 + 1;
	else
		return 0x48000001;
}


int MakeB(int F, int T)
{
	if (F > T)
		return 0x4C000000 - (F - T);
	else if (F < T)
		return T - F + 0x48000000;
	else
		return 0x48000000;
}

void PatchInJump(int Address, int Destination, bool Linked) {

	// use this data to copy over the address
	int FuncBytes[4];
	// Get the actual destination address
	Destination = *(int*)Destination;
	FuncBytes[0] = 0x3D600000 + ((Destination >> 16) & 0xFFFF); // lis 	%r11, dest>>16
	if (Destination & 0x8000) // If bit 16 is 1
		FuncBytes[0] += 1;
	FuncBytes[1] = 0x396B0000 + (Destination & 0xFFFF); // addi	%r11, %r11, dest&0xFFFF
	FuncBytes[2] = 0x7D6903A6; // mtctr	%r11
	FuncBytes[3] = 0x4E800420; // bctr
	if (Linked)
		FuncBytes[3] += 1; // bctrl
	Memcpy((void*)Address, FuncBytes, 4 * 4);
}

void HookFunctionStart(int Address, int saveStub, int Destination, int special = 0) {

	// Get the actual addresses
	saveStub = *(int*)saveStub;
	int BranchtoAddress = Address + (4 * 4);
	// use this data to copy over the stub
	int StubData[8];
	StubData[0] = 0x3D600000 + ((BranchtoAddress >> 16) & 0xFFFF); // lis 	%r11, dest>>16
	if (BranchtoAddress & 0x8000) // If bit 16 is 1
		StubData[0] += 1;
	StubData[1] = 0x396B0000 + (BranchtoAddress & 0xFFFF); // addi	%r11, %r11, dest&0xFFFF
	StubData[2] = 0x7D6903A6; // mtctr	%r11
	Memcpy(&StubData[3], (void*)Address, 4 * 4);// copy the 4 instructions
	StubData[7] = 0x4E800420; // bctr
	switch (special)
	{
	case 1:
		StubData[4] = MakeBL(saveStub + (4 * 4), 0xF1F5DC);
		break;
	case 2:
		StubData[5] = MakeBL(saveStub + (5 * 4), 0xF1F654);
		StubData[6] = MakeBL(saveStub + (6 * 4), 0xF1F6B0);
		break;
	case 3:
		StubData[5] = MakeBL(saveStub + (5 * 4), 0xF1F674);
		StubData[6] = MakeBL(saveStub + (6 * 4), 0xF1F6E4);
		break;
	case 4:
		StubData[5] = MakeBL(saveStub + (5 * 4), 0xF1F690);
		StubData[6] = MakeBL(saveStub + (6 * 4), 0xF1F6E4);
		break;
	default:
		break;
	}
	Memcpy((void*)saveStub, StubData, 8 * 4);
	PatchInJump(Address, Destination, false);
}

void MidFunctionHook(int addressFrom, int destination)
{
	int b = MakeBL(addressFrom, *(int*)(destination));
	memcpy((void*)addressFrom, &b, 4);
}

uint32_t MemorySearch(uint32_t startAddress, size_t searchSize, const void *data, size_t dataSize)
{
	char *src = (char *)startAddress;
	while (searchSize-- > 0)
	{
		if (!memcmp(src, data, dataSize))
			return (uint32_t)src;
		src++;
	}
	return 0;
}

sys_prx_segment_info_t GetModuleSegmentInfo(const char *moduleName, uint32_t segment)
{
	sys_prx_module_info_t info;
	sys_prx_segment_info_t segments[10];
	char filename[SYS_PRX_MODULE_FILENAME_SIZE];
	info.size = sizeof(info);
	info.segments = segments;
	info.segments_num = sizeof(segments) / sizeof(sys_prx_segment_info_t);
	info.filename = filename;
	info.filename_size = sizeof(filename);
	sys_prx_get_module_info(sys_prx_get_module_id_by_name(moduleName, NULL, NULL), NULL, &info);
	return info.segments[segment];
}

opd_s * GetSysPrxForUserFunction(uint32_t fnid)
{
	uint32_t ImportFind = 0x4000000;
	sys_prx_segment_info_t prx_info = GetModuleSegmentInfo("liblv2", 0);
	uint32_t ImportStart = MemorySearch(prx_info.base, prx_info.filesz, &ImportFind, 4);
	uint32_t * FNIDArray = (uint32_t *)*(uint32_t*)(ImportStart + 0x8);
	opd_s ** FNIDStubArray = (opd_s **)*(uint32_t*)(ImportStart + 0xC);
	for (int16_t i = 0; i < *(int16_t*)(ImportStart - 0x6); i++)
	{
		if (FNIDArray[i] == fnid)
		{
			return FNIDStubArray[i];
		}
	}
}

int IndexOf(char *arrayToSearch, char *pattern, int searchArrSize, int patternSize)
{
	if (patternSize > searchArrSize)
		return -1;
	for (int i = 0; i < searchArrSize - patternSize; i++)
	{
		bool found = true;
		for (int j = 0; j < patternSize; j++)
		{
			if (arrayToSearch[i + j] != pattern[j])
			{
				found = false;
				break;
			}
		}
		if (found)
		{
			return i;
		}
	}
	return -1;
}

int FindAddress(int startAddress, int endAddress, char *find_bytes, int find_length)
{
	for (int i = startAddress; i <= endAddress; i += 0x10000)
	{
		char *find_buffer = (char*)0x10090000;
		memcpy(find_buffer, (void*)i, 0x10000);
		int foundIndex = IndexOf(find_buffer, find_bytes, 0x10000, find_length);
		if (foundIndex != -1)
		{
			return i + foundIndex;
		}
	}
	return -1;
}

void reverse(char s[])
{
	int i, j;
	char c;

	for (i = 0, j = strlen(s) - 1; i<j; i++, j--) {
		c = s[i];
		s[i] = s[j];
		s[j] = c;
	}
}

void Itoa(int n, char s[]) {
	int i, sign;

	if ((sign = n) < 0)  /* record sign */
		n = -n;          /* make n positive */
	i = 0;
	do {		/* generate digits in reverse order */
		s[i++] = n % 10 + '0';	/* get next digit */
	} while ((n /= 10) > 0);	/* delete it */
	if (sign < 0)
		s[i++] = '-';
	s[i] = '\0';
	reverse(s);
}

bool isdigit(char Num) {
	return (Num >= 0x30 && Num <= 0x39);
}

int Atoi(const char *c) {
	int value = 0;
	int sign = 1;
	if (*c == '+' || *c == '-') {
		if (*c == '-') sign = -1;
		c++;
	}
	while (isdigit(*c)) {
		value *= 10;
		value += (int)(*c - '0');
		c++;
	}
	return value * sign;
}

struct vec3_t
{
	float x, y, z;
	vec3_t()
	{
		x = y = z = 0;
	}
	vec3_t(float x, float y, float z)
	{
		this->x = x; this->y = y; this->z = z;
	}
	vec3_t(float *fArray)
	{
		this->x = fArray[0]; this->y = fArray[1]; this->z = fArray[2];
	}
	vec3_t operator*(float num)
	{
		return vec3_t(this->x * num, this->y * num, this->z * num);
	}
	vec3_t operator+(const vec3_t &vec)
	{
		return vec3_t(this->x + vec.x, this->y + vec.y, this->z + vec.z);
	}
	vec3_t operator-(const vec3_t &vec)
	{
		return vec3_t(this->x - vec.x, this->y - vec.y, this->z - vec.z);
	}
	bool operator==(const vec3_t &vec)
	{
		return (this->x == vec.x && this->y == vec.y && this->z == vec.z);
	}
	bool operator!=(const vec3_t &vec)
	{
		return (this->x != vec.x && this->y != vec.y && this->z != vec.z);
	}
	float Length()
	{
		return (float)sqrt(this->x * this->x + this->y * this->y + this->z * this->z);
	}
	float Length2D()
	{
		return (float)sqrt(this->x * this->x + this->z * this->z);
	}
	vec3_t Normalize()
	{
		vec3_t vector;
		float length = this->Length();
		if (length != 0)
		{
			vector.x = this->x / length;
			vector.y = this->y / length;
			vector.z = this->z / length;
		}
		return vector;
	}
	float DistanceTo(const vec3_t &vec)
	{
		float a = (float)(this->x - vec.x);
		float b = (float)(this->y - vec.y);
		float c = (float)(this->z - vec.z);
		return (float)sqrt((a * a) + (b * b) + (c * c));
	}
};

struct vec2_t
{
	float x;
	float y;
	vec2_t()
	{
		x = y = 0;
	}
	vec2_t(float x, float y)
	{
		this->x = x; this->y = y;
	}
};

class Matrix
{
public:
	float m[4][4];

	Matrix()
	{
		m[0][0] = 0; m[0][1] = 0; m[0][2] = 0; m[0][3] = 0;
		m[1][0] = 0; m[1][1] = 0; m[1][2] = 0; m[1][3] = 0;
		m[2][0] = 0; m[2][1] = 0; m[2][2] = 0; m[2][3] = 0;
		m[3][0] = 0; m[3][1] = 0; m[3][2] = 0; m[3][3] = 0;
	}

	float operator() (const int r, const int c)
	{
		return m[r][c];
	}

	void PrintMatrix()
	{
		for (int r = 0; r < 4; r++)
		{
			for (int c = 0; c < 4; c++)
			{
				char buff[50];
				_snprintf(buff, 50, "%0.2f", m[r][c]);
				Printf("%i, %i: %s\n", r, c, buff);
			}
		}
	}
};