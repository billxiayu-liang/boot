/*
 * Copyright (c) 2007-2019 Allwinnertech Co., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */
#include <linux/kernel.h>
#include <linux/libfdt.h>
#include <drm/drm_print.h>
#include <drm/drm_modes.h>
#include "load_file.h"
#include "sunxi_drm_parameter.h"

#define PARAMETER_PART_NAME	"Reserve0"
#define PARAMETER_FILE_NAME	"disp_rsl.fex"

struct type_name {
	uint32_t connector_type;
	char name[64];
};

struct type_name type_names[] = {
	/* { DRM_MODE_CONNECTOR_Unknown,     "unknow"    }, */
	{ DRM_MODE_CONNECTOR_VGA,         "vga"       },
	{ DRM_MODE_CONNECTOR_DVII,        "dvii"      },
	{ DRM_MODE_CONNECTOR_DVID,        "dvid"      },
	{ DRM_MODE_CONNECTOR_DVIA,        "dvia"      },
	{ DRM_MODE_CONNECTOR_Composite,   "composite" },
	{ DRM_MODE_CONNECTOR_SVIDEO,      "svideo"    },
	{ DRM_MODE_CONNECTOR_LVDS,        "lvds"      },
	{ DRM_MODE_CONNECTOR_Component,   "component" },
	{ DRM_MODE_CONNECTOR_9PinDIN,     "9pindin"   },
	{ DRM_MODE_CONNECTOR_DisplayPort, "dp"        },
	{ DRM_MODE_CONNECTOR_HDMIA,       "hdmi"      },
	{ DRM_MODE_CONNECTOR_HDMIB,       "hdmi"      },
	{ DRM_MODE_CONNECTOR_TV,          "tv"        },
	{ DRM_MODE_CONNECTOR_eDP,         "edp"       },
	{ DRM_MODE_CONNECTOR_VIRTUAL,     "virtual"   },
	{ DRM_MODE_CONNECTOR_DSI,         "dsi"       },
	{ DRM_MODE_CONNECTOR_DPI,         "rgb"       },
	{ DRM_MODE_CONNECTOR_WRITEBACK,   "writeback" },
	{ DRM_MODE_CONNECTOR_SPI,         "spi"       },
	{ DRM_MODE_CONNECTOR_USB,         "usb"       },
};

struct max_connector_count {
	uint32_t connector_type;
	uint32_t max_count;
};

struct max_connector_count max_connector_counts[] = {
	{ DRM_MODE_CONNECTOR_LVDS,  3 },
	{ DRM_MODE_CONNECTOR_DPI,   2 },
	{ DRM_MODE_CONNECTOR_DSI,   2 },
	{ DRM_MODE_CONNECTOR_eDP,   1 },
	{ DRM_MODE_CONNECTOR_HDMIA, 1 },
};

uint32_t support_connector_types[] = {
	DRM_MODE_CONNECTOR_LVDS,
	DRM_MODE_CONNECTOR_DPI,
	DRM_MODE_CONNECTOR_DSI,
	DRM_MODE_CONNECTOR_eDP,
	DRM_MODE_CONNECTOR_HDMIA,
};

static int get_connector_type_name(uint32_t connector_type, char *name, int size)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(type_names); i++) {
		if (connector_type == type_names[i].connector_type) {
			strncpy(name, type_names[i].name, size);
			return 0;
		}
	}
	return -1;
}

static int get_max_connector_count(uint32_t connector_type)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(max_connector_counts); i++) {
		if (connector_type == max_connector_counts[i].connector_type)
			return max_connector_counts[i].max_count;
	}
	return 0;
}

static int disable_all_route(void)
{
	int i, j, k;
	int root_node, routes_node, route_node;
	char type_name[64];
	char route_name[64];
	int max_connector_count;

	root_node = fdt_path_offset(working_fdt, "/soc/sunxi-drm");
	if (root_node < 0) {
		DRM_ERROR("Can't found /soc/sunxi-drm!\n");
		return -1;
	}

	routes_node = fdt_subnode_offset(working_fdt, root_node, "route");

	for (i = 0; i < ARRAY_SIZE(support_connector_types); i++) {
		memset(type_name, 0, sizeof(type_name));
		if (get_connector_type_name(support_connector_types[i], type_name,
									sizeof(type_name) - 1))
			continue;

		max_connector_count = get_max_connector_count(support_connector_types[i]);
		if (max_connector_count <= 0)
			continue;

		/* tick_printf("type_name: %s max_connector_count: %d\n", */
		/*             type_name, max_connector_count); */

		/* TODO: get max display count */
		for (j = 0; j < 2; j++) {
			for (k = 0; k < max_connector_count; k++) {
				memset(route_name, 0, sizeof(route_name));
				snprintf(route_name, sizeof(route_name) - 1, "disp%d_%s%d",
					 j, type_name, k);

				/* tick_printf("route_name: %s\n", route_name); */

				route_node = fdt_subnode_offset(working_fdt,
								routes_node, route_name);
				if (route_node < 0) {
					DRM_ERROR("Can't find route: %s\n", route_name);
					continue;
				}

				fdt_setprop_u32(working_fdt, route_node, "enable", 0);
			}
		}
	}
	return 0;
}

int sunxi_drm_parameter_update_uboot_dts(void)
{
	struct file_info_t *file = load_file(PARAMETER_FILE_NAME, PARAMETER_PART_NAME);
	struct DisplayParameter *base = file ? file->file_addr : NULL;
	struct ScreenParameter *sparam = NULL;
	int i;
	char type_name[64];
	char route_name[64];
	int root_node, routes_node, route_node;

	if (!file)
		return -1;

	root_node = fdt_path_offset(working_fdt, "/soc/sunxi-drm");
	if (root_node < 0) {
		DRM_ERROR("Can't found /soc/sunxi-drm!\n");
		return -1;
	}

	routes_node = fdt_subnode_offset(working_fdt, root_node, "route");

	disable_all_route();

	for (i = 0; i < MAX_SCREEN_PARAMS; i++) {
		sparam = file->file_addr + base->screens[i].parameterOffset;
		if (!sparam->enable)
			continue;

		memset(type_name, 0, sizeof(type_name));
		if (get_connector_type_name(base->screens[i].connectorType, type_name,
					    sizeof(type_name) - 1))
			continue;

		memset(route_name, 0, sizeof(route_name));
		snprintf(route_name, sizeof(route_name) - 1, "disp%d_%s%d",
				sparam->connector.de_id, type_name, sparam->id);

		route_node = fdt_subnode_offset(working_fdt, routes_node, route_name);
		if (route_node < 0) {
			DRM_ERROR("Can't find route: %s\n", route_name);
			continue;
		}

		tick_printf("enable %s\n", route_name);

		fdt_setprop_u32(working_fdt, route_node, "enable", 1);
	}

	return 0;
}

int sunxi_drm_parameter_update_kernel_dts(void)
{
	struct file_info_t *file = load_file(PARAMETER_FILE_NAME, PARAMETER_PART_NAME);
	struct DisplayParameter *base = file ? file->file_addr : NULL;
	struct ScreenParameter *sparam = NULL;
	int i;
	char type_name[64];
	char primary_key[64];
	int connector_node;

	if (!file)
		return -1;

	for (i = 0; i < MAX_SCREEN_PARAMS; i++) {
		sparam = file->file_addr + base->screens[i].parameterOffset;

		memset(type_name, 0, sizeof(type_name));
		if (get_connector_type_name(base->screens[i].connectorType, type_name,
					    sizeof(type_name) - 1))
			continue;

		memset(primary_key, 0, sizeof(primary_key));
		snprintf(primary_key, sizeof(primary_key), "/soc/%s%d", type_name, sparam->id);

		connector_node = fdt_path_offset(working_fdt, primary_key);
		if (connector_node < 0) {
			DRM_ERROR("Can't find primary_key: %s\n", primary_key);

			if (connector_node < 0) {
				DRM_ERROR("Can't find primary_key: %s\n", primary_key);
				continue;
			}
		}

		/* tick_printf("%s: priority: %d best_crtc: %d\n", primary_key, */
		/*             sparam->connector.priority, */
		/*             sparam->connector.best_crtc); */
		fdt_setprop_u32(working_fdt, connector_node, "priority",
				sparam->connector.priority);
		fdt_setprop_u32(working_fdt, connector_node, "best_crtc",
				sparam->connector.best_crtc);
	}

	return 0;
}

int sunxi_drm_parameter_get_mode_info(uint32_t connector_type, uint32_t connector_id,
									  drmModeModeInfo *info)
{
	struct file_info_t *file = load_file(PARAMETER_FILE_NAME, PARAMETER_PART_NAME);
	struct DisplayParameter *base = file ? file->file_addr : NULL;
	struct ScreenParameter *sparam = NULL;
	int i = 0;

	if (!info || !file)
		return -1;

	memset(info, 0, sizeof(*info));

	for (i = 0; i < MAX_SCREEN_PARAMS; i++) {
		if (base->screens[i].connectorType != connector_type ||
		    base->screens[i].connectorId != connector_id)
			continue;

		sparam = file->file_addr + base->screens[i].parameterOffset;
		memcpy(info, &sparam->connector.info, sizeof(*info));
		return 0;
	}

	return -1;
}

int sunxi_drm_parameter_get_logo_name(uint32_t connector_type, uint32_t connector_id,
				      char *logo, int size)
{
	struct file_info_t *file = load_file(PARAMETER_FILE_NAME, PARAMETER_PART_NAME);
	struct DisplayParameter *base = file ? file->file_addr : NULL;
	struct ScreenParameter *sparam = NULL;
	int i = 0;

	if (!file || !logo)
		return -1;

	for (i = 0; i < MAX_SCREEN_PARAMS; i++) {
		if (base->screens[i].connectorType != connector_type ||
		    base->screens[i].connectorId != connector_id)
			continue;

		sparam = file->file_addr + base->screens[i].parameterOffset;
		if (!strlen((const char *)(sparam->connector.logo)))
			return -1;
		strncpy(logo, (const char *)sparam->connector.logo, size);
		return 0;
	}

	return -1;
}
