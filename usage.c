#include "myheader.h"

int usage()
{
	char *message =
	"pm_select_read [options] ip_address ...\n"
	"-d debug\n"
	"-D data_save_dir\n"
	"-e num_of_event\n"
	"-n num_of_request\n"
	"-v verbose\n"
	"-S usleep before sending length request\n"
	"-T time: finish after time sec (may be float number)\n"
	"\n"
	"If you use modern enough shell (bash, zsh etc), you may specify IP addresses as\n"
	"192.168.0.{16..35}\n"
	;
	fprintf(stderr, "%s", message);
	return 0;
}
