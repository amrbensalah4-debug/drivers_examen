/*
 * fanctl : user space fan controller.
 * Reads the temperature from the lps25h driver and decides
 * whether the fan should run. The driver only reads the sensor,
 * the policy stays here.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define DEVICE		"/dev/lps25h"
#define FAN_ON_C	25.0
#define FAN_OFF_C	23.0

static int read_temp(double *temp)
{
	char buf[32];
	FILE *f = fopen(DEVICE, "r");

	if (!f) {
		perror("open " DEVICE);
		return -1;
	}
	if (!fgets(buf, sizeof(buf), f)) {
		perror("read " DEVICE);
		fclose(f);
		return -1;
	}
	fclose(f);
	*temp = atof(buf);
	return 0;
}

int main(int argc, char **argv)
{
	int loops = (argc > 1) ? atoi(argv[1]) : 5;
	int fan = 0;
	double temp;

	for (int i = 0; i < loops; i++) {
		if (read_temp(&temp))
			return 1;

		if (!fan && temp >= FAN_ON_C)
			fan = 1;
		else if (fan && temp <= FAN_OFF_C)
			fan = 0;

		printf("temperature %.3f C -> fan %s\n",
		       temp, fan ? "ON" : "OFF");
		fflush(stdout);
		if (i < loops - 1)
			sleep(1);
	}
	return 0;
}
