#include "Debug.h"
#include "app_main.h"
#include "bsp_delay.h"

int main(void)
{
	bsp_delay_init();
	debug_init();

	debug_println("Water Quality Level Monitor");

	app_main_start();

	while (1)
	{
	}
}