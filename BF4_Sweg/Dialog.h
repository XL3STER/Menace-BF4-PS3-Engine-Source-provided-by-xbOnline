#include <sys/sys_time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/timer.h>
#include <sysutil/sysutil_oskdialog.h>
#include <sysutil/sysutil_msgdialog.h>

enum MSG_MODES
{
	MODE_IDLE = 0,
	MODE_ERRORCODE_DIALOG_TEST,
	MODE_STRING_OK,
	MODE_STRING_YESNO,
	MODE_STRING_DIALOG_3,
	MODE_STRING_DIALOG_4,
	MODE_STRING_DIALOG_5,
	MODE_CHECK_PROGRESSBAR_1,
	MODE_RUNNING,
	MODE_CHECK_TIMEOUT,
	MODE_TIMEOUT_NEXT,
	MODE_EXIT
};

uint32_t type_dialog_ok =
CELL_MSGDIALOG_TYPE_SE_TYPE_NORMAL | CELL_MSGDIALOG_TYPE_BG_VISIBLE | CELL_MSGDIALOG_TYPE_BUTTON_TYPE_OK |
CELL_MSGDIALOG_TYPE_DISABLE_CANCEL_OFF | CELL_MSGDIALOG_TYPE_DEFAULT_CURSOR_OK;

int dialog_ret = 0;

void dialog_fun2(int button_type, void *userData __attribute__((unused)))
{

	switch (button_type) {
	case CELL_MSGDIALOG_BUTTON_OK:
	case CELL_MSGDIALOG_BUTTON_ESCAPE:
	case CELL_MSGDIALOG_BUTTON_NONE:

		dialog_ret = 1;
		break;
	default:
		break;
	}
}

void wait_dialog(void)
{
	while (!dialog_ret) {
		cellSysutilCheckCallback();
		Sleep(1);
	}
}