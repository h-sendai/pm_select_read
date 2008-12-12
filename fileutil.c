#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <stdio.h>
#include <fcntl.h>

#include "pm_select_read.h"

int fopen_file(char *dir, host_info *hp)
{
	FILE *fp;
	strcat(hp->filepath, dir);
	strcat(hp->filepath, "/");
	strcat(hp->filepath, hp->ip_address);
	strcat(hp->filepath, ".dat");

	if ( (fp = fopen(hp->filepath, "w")) == NULL) {
		fprintf(stderr, "%s ", hp->filepath);
		perror("fopen");
		return -1;
	}

	hp->fp = fp;
	return 0;
}
