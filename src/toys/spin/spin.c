#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/time.h>

double get_time()
{
	struct timeval t;
	int rc = gettimeofday(&t, NULL);
	assert(rc == 0);
	return (double)t.tv_sec + (double)t.tv_usec / 1e6;
}

void spin(int howlong)
{
	double t = get_time();
	while ((get_time() - t) < (double)howlong)
		; // do nothing in loop
}

int main(int argc, char *argv[])
{
	int howlong = atoi(argv[1]);
	spin(howlong);
	return 0;
}
