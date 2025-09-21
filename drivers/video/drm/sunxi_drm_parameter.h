/*
 * Copyright (c) 2007-2024 Allwinnertech Co., Ltd.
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
#ifndef _SUNXI_DRM_PARAMETER_H
#define _SUNXI_DRM_PARAMETER_H

#include <drm/drm_modes.h>

#define GAMMALUT_MAX_SIZE       1024
#define MAX_SCREEN_PARAMS       16
#define BACKUP_PARAM_OFFSET     512

typedef struct _drmModeModeInfo {
	uint32_t clock;
	uint16_t hdisplay, hsync_start, hsync_end, htotal, hskew;
	uint16_t vdisplay, vsync_start, vsync_end, vtotal, vscan;

	uint32_t vrefresh;

	uint32_t flags;
	uint32_t type;
	char name[DRM_DISPLAY_MODE_LEN];
} drmModeModeInfo;

struct GammaLutParameter {
	uint32_t             size;
	struct drm_color_lut data[GAMMALUT_MAX_SIZE];
};

struct OverScanParameter {
	uint32_t left;
	uint32_t right;
	uint32_t top;
	uint32_t bottom;
	uint32_t maxValue;
};

struct DEColorCtm {
	uint64_t matrix[12];
	uint8_t  enable;
};

struct EnhanceParameter {
	uint32_t          brightness;
	uint32_t          saturation;
	uint32_t          contrast;
	uint32_t          hue;
	uint32_t          enable;
	uint32_t          sRGBWhitePoint;
	struct DEColorCtm ctm;
};

struct FrameBufferInfo {
	uint32_t width;
	uint32_t height;
	uint32_t fps;
	uint32_t dpix;
	uint32_t dpiy;
};

struct ConnectorParameter {
	drmModeModeInfo        info;
	uint32_t               mode;
	uint32_t               pixelFormat;
	uint32_t               dataspace;
	uint32_t               de_id;
	uint32_t               priority;
	uint32_t               best_crtc;
	struct FrameBufferInfo fb;
	uint8_t                logo[32];
};

struct ScreenParameter {
	uint8_t                   name[12];
	uint32_t                  id;
	uint8_t                   enable;

	struct ConnectorParameter connector;
	struct EnhanceParameter   enhance;
	struct OverScanParameter  overscan;
	struct GammaLutParameter  gammaLut;

	uint32_t                  checksum;
};

struct Screen {
	uint32_t connectorType;
	uint32_t connectorId;
	uint32_t parameterOffset;
	uint32_t backupParameterOffset;
};

struct Header {
	uint8_t  name[12];
	uint32_t version;
};

struct DisplayParameter {
	struct Header          header;
	struct Screen          screens[MAX_SCREEN_PARAMS];
	struct ScreenParameter screenParameters[MAX_SCREEN_PARAMS];

	/* BACKUP */
	uint8_t                reserved[BACKUP_PARAM_OFFSET];
	struct ScreenParameter backupScreenParameters[MAX_SCREEN_PARAMS];
};

int sunxi_drm_parameter_update_uboot_dts(void);
int sunxi_drm_parameter_update_kernel_dts(void);
int sunxi_drm_parameter_get_mode_info(uint32_t connector_type, uint32_t connector_id,
				      drmModeModeInfo *info);
int sunxi_drm_parameter_get_logo_name(uint32_t connector_type, uint32_t connector_id,
				      char *logo, int size);

#endif /* _SUNXI_DRM_PARAMETER_H */
