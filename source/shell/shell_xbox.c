/*
SHELL_XBOX.C
*/

/* ---------- headers */

#include "cseries.h"
#include "shell.h"
#include "shell_windows.h"
#include "objects.h"
#include "collision_bsp.h"
#include "render.h"
#include "network_game_globals.h"
#include "rasterizer.h"
#include "input.h"
#include "game_state.h"
#include "sound_manager.h"
#include "main.h"
#include "physical_memory_map.h"
#include "attract_mode.h"
#include "marketing_and_strategic_business_development.h"
#include "rasterizer/xbox/rasterizer_xbox.h"

/* ---------- prototypes */

static void fuck_code_in_the_eye(
	void);

/* ---------- globals */

static char faked_xbox_command_line[8] = { 0 };

/* ---------- public code */

boolean shell_platform_initialize(
	void)
{
	LAUNCH_DATA launch_data;
	DWORD launch_data_type;

	if (!XGetLaunchInfo(&launch_data_type, &launch_data) &&
		launch_data_type == LDT_TITLE &&
		!csstrcmp((const char *)launch_data.Data, "XDEMOS"))
	{
		csstrncat(faked_xbox_command_line, "xdemo ", NUMBEROF(faked_xbox_command_line) - 1);
		faked_xbox_command_line[NUMBEROF(faked_xbox_command_line) - 1] = '\0';
	}

	return TRUE;
}

void
shell_platform_verify(
	void)
{
	physical_memory_verify();

	return;
}

void
shell_platform_dispose(
	void)
{
	return;
}

void
shell_screen_pause(
	boolean paused)
{
	return;
}

const char *shell_get_command_line(
	void)
{
	return faked_xbox_command_line;
}

void
shell_idle(
	void)
{
	return;
}

int main(
	void)
{
	fuck_code_in_the_eye();
	rasterizer_preinitialize__fill_you_up_with_the_devils_cock();
	physical_memory_allocate();

	__try
	{
		if (shell_initialize())
		{
			main_loop();
			shell_dispose();
		}
	}
	__except (generic_exception_filter(GetExceptionCode(), GetExceptionInformation()))
	{
		halt_and_catch_fire();
	}

	return EXIT_SUCCESS;
}

/* ---------- private code */

static void
fuck_code_in_the_eye(
	void)
{
	DWORD flOldProtect;
	PDM_WALK_MODSECT walk_modsect;
	DMN_SECTIONLOAD section_load;
	PDM_WALK_MODULES walk_modules;
	DMN_MODLOAD module_load;

	walk_modsect = NULL;
	walk_modules = NULL;

	while (DmWalkLoadedModules(&walk_modules, &module_load) != XBDM_ENDOFLIST)
	{
		walk_modsect = NULL;

		while (DmWalkModuleSections(&walk_modsect, module_load.Name, &section_load) != XBDM_ENDOFLIST)
		{
			if (fuck_code_in_the_eye > section_load.BaseAddress &&
				fuck_code_in_the_eye < (void *)((char *)section_load.BaseAddress + section_load.Size))
			{
				VirtualProtect(section_load.BaseAddress, section_load.Size, PAGE_READONLY, &flOldProtect);
				DmCloseModuleSections(walk_modsect);

				break;
			}
		}
	}

	return;
}
