#include <Windows.h>
#include <stdint.h>
#include <string.h>

#include "EasyMCU.h"

#ifdef TEXT
#undef TEXT
#endif

#include "mem.h"


#define H 1
#define L 0
#define IMG_W VMEM_STRIDE
#define IMG_H VMEM_HEIGHT

static const uint8_t font_10x10[95][10][10] =
{
	/*   */
	{
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* ! */
	{
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* " */
	{
	{L,H,H,L,L,L,H,H,L,L},
	{L,H,H,L,L,L,H,H,L,L},
	{L,H,H,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* # */
	{
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,H,H,L,L,H,H,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,H,H,L,L,H,H,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* $ */
	{
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{L,L,H,H,H,H,H,L,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,H,H,H,H,H,H,L,L},
	{L,L,L,L,H,H,H,H,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	},

	/* % */
	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* & */
	{
	{L,L,H,H,H,H,L,L,L,L},
	{L,H,H,L,L,L,H,H,L,L},
	{L,H,H,L,L,L,H,H,L,L},
	{L,L,H,H,H,H,L,L,L,L},
	{L,H,H,L,L,H,H,L,L,L},
	{H,H,L,L,H,H,L,L,H,H},
	{H,H,L,H,H,L,L,H,H,L},
	{L,H,H,H,L,L,H,H,L,L},
	{L,L,H,H,H,H,L,H,H,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* ' */
	{
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* ( */
	{
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	},

	/* ) */
	{
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	},

	/* * */
	{
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* + */
	{
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* , */
	{
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,H,H,H,H,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* - */
	{
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* . */
	{
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* / */
	{
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* 0 */
	{
	{L,H,H,H,H,H,H,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,H,H,H,H,H,H,L},
	},
	/* 1 */
	{
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,H,H,H,L,L,L,L,L},
	{L,H,H,H,H,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	},
	/* 2 */
	{
	{L,H,H,H,H,H,H,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	},
	/* 3 */
	{
	{H,H,H,H,H,H,H,H,H,L},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,H,H,H,L,L,L},
	{L,L,L,L,H,H,H,L,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,H,H,H,H,H,H,L},
	},
	/* 4 */
	{
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,H,L,L,L,L},
	{L,L,H,H,L,H,L,L,L,L},
	{L,H,H,L,L,H,L,L,L,L},
	{H,H,L,L,L,H,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,L,H,L,L,L,L},
	{L,L,L,L,L,H,L,L,L,L},
	{L,L,L,L,L,H,L,L,L,L},
	{L,L,L,L,L,H,L,L,L,L},
	},
	/* 5 */
	{
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,L,L},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,H,H,H,H,H,H,L},
	},
	/* 6 */
	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,L,H,H},
	{L,L,H,H,H,H,H,H,L,L},
	},
	/* 7 */
	{
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	},
	/* 8 */
	{
	{L,H,H,H,H,H,H,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,H,H,H,H,H,H,L},
	{L,H,H,H,H,H,H,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,H,H,H,H,H,H,L},
	},
	/* 9 */
	{
	{L,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,H,H,L},
	{L,H,H,H,H,H,H,H,L,L},
	},

	/* : */
	{
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* ; */
	{
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,H,H,H,H,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* < */
	{
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* = */
	{
	{L,L,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* > */
	{
	{H,H,L,L,L,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* ? */
	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* @ */
	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,L,H,H},
	{H,H,L,L,H,H,H,L,H,H},
	{H,H,L,H,H,L,L,H,H,H},
	{H,H,L,H,H,L,L,H,H,H},
	{H,H,L,L,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{L,L,H,H,H,H,H,H,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},

	/* A */
	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	},

	/* B */
	{
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,L,L},
	},

	{
	{ L,L,H,H,H,H,H,H,L,L },
	{ L,H,H,L,L,L,L,H,H,L },
	{ H,H,L,L,L,L,L,L,H,H },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,H,H },
	{ L,H,H,L,L,L,L,H,H,L },
	{ L,L,H,H,H,H,H,H,L,L },
	},

	{
	{ H,H,H,H,H,H,H,L,L,L },
	{ H,H,L,L,L,L,H,H,L,L },
	{ H,H,L,L,L,L,L,H,H,L },
	{ H,H,L,L,L,L,L,L,H,H },
	{ H,H,L,L,L,L,L,L,H,H },
	{ H,H,L,L,L,L,L,L,H,H },
	{ H,H,L,L,L,L,L,L,H,H },
	{ H,H,L,L,L,L,L,H,H,L },
	{ H,H,L,L,L,L,H,H,L,L },
	{ H,H,H,H,H,H,H,L,L,L },
	},

	{
	{ H,H,H,H,H,H,H,H,H,H },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,H,H,H,H,H,H,L,L },
	{ H,H,H,H,H,H,H,H,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,H,H,H,H,H,H,H,H },
	},

	{
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	},

	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,H,H,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,H,H,H,H,L,L},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	},

	{
	{L,L,L,L,H,H,H,H,H,H},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{H,H,L,L,L,L,H,H,L,L},
	{H,H,L,L,L,L,H,H,L,L},
	{L,H,H,L,L,L,H,H,L,L},
	{L,L,H,H,H,H,H,L,L,L},
	},

	{
	{H,H,L,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,H,H,L,L},
	{H,H,L,L,L,H,H,L,L,L},
	{H,H,L,L,H,H,L,L,L,L},
	{H,H,L,H,H,L,L,L,L,L},
	{H,H,H,H,L,L,L,L,L,L},
	{H,H,L,H,H,L,L,L,L,L},
	{H,H,L,L,H,H,L,L,L,L},
	{H,H,L,L,L,H,H,L,L,L},
	{H,H,L,L,L,L,H,H,L,L},
	},

	{
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,L,L,H,H,H,H},
	{H,H,L,H,H,H,H,L,H,H},
	{H,H,L,L,H,H,L,L,H,H},
	{H,H,L,L,H,H,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,L,L,L,L,L,H,H},
	{H,H,L,H,L,L,L,L,H,H},
	{H,H,L,L,H,L,L,L,H,H},
	{H,H,L,L,L,H,L,L,H,H},
	{H,H,L,L,L,L,H,L,H,H},
	{H,H,L,L,L,L,L,H,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,H,H,H,H,L,L},
	},

	{
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	},

	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,H,L,H,H},
	{H,H,L,L,L,L,L,H,H,L},
	{L,H,H,L,L,L,L,H,H,H},
	{L,L,H,H,H,H,H,H,L,H},
	},

	{
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,H,H,L,L,L,L},
	{H,H,L,L,L,H,H,L,L,L},
	{H,H,L,L,L,L,H,H,L,L},
	{H,H,L,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{L,L,H,H,H,H,H,H,H,L},
	{L,H,H,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{L,H,H,H,H,H,H,H,L,L},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,H,H,L},
	{H,H,H,H,H,H,H,H,L,L},
	},

	{
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,H,H,H,H,L,L},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,H,H,L,L,H,H},
	{H,H,L,L,H,H,L,L,H,H},
	{H,H,L,H,H,L,H,H,H,H},
	{H,H,L,H,H,L,H,H,H,H},
	{H,H,H,H,L,L,H,H,H,H},
	{H,H,H,H,L,L,H,H,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	},

	{
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	},

	/* [ */
	{
	{ H,H,H,H,L,L,L,L,L,L },
	{ H,H,H,H,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,H,H,L,L,L,L,L,L },
	{ H,H,H,H,L,L,L,L,L,L },
	},

	/* \ */
	{
	{L,H,H,L,L,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},
	/* ] */
	{
	{ L,L,L,L,L,L,H,H,H,H },
	{ L,L,L,L,L,L,H,H,H,H },
	{ L,L,L,L,L,L,L,L,H,H },
	{ L,L,L,L,L,L,L,L,H,H },
	{ L,L,L,L,L,L,L,L,H,H },
	{ L,L,L,L,L,L,L,L,H,H },
	{ L,L,L,L,L,L,L,L,H,H },
	{ L,L,L,L,L,L,L,L,H,H },
	{ L,L,L,L,L,L,H,H,H,H },
	{ L,L,L,L,L,L,H,H,H,H },
	},
	/* ^ */
	{
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},
	/* _ */
	{
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,H,H,H,H,H,H,L,L},
	{L,L,H,H,H,H,H,H,L,L},
	},
	/* ` */
	{
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	},
	/* A */
	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	},

	/* B */
	{
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,L,L},
	},

	{
	{ L,L,H,H,H,H,H,H,L,L },
	{ L,H,H,L,L,L,L,H,H,L },
	{ H,H,L,L,L,L,L,L,H,H },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,H,H },
	{ L,H,H,L,L,L,L,H,H,L },
	{ L,L,H,H,H,H,H,H,L,L },
	},

	{
	{ H,H,H,H,H,H,H,L,L,L },
	{ H,H,L,L,L,L,H,H,L,L },
	{ H,H,L,L,L,L,L,H,H,L },
	{ H,H,L,L,L,L,L,L,H,H },
	{ H,H,L,L,L,L,L,L,H,H },
	{ H,H,L,L,L,L,L,L,H,H },
	{ H,H,L,L,L,L,L,L,H,H },
	{ H,H,L,L,L,L,L,H,H,L },
	{ H,H,L,L,L,L,H,H,L,L },
	{ H,H,H,H,H,H,H,L,L,L },
	},

	{
	{ H,H,H,H,H,H,H,H,H,H },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,H,H,H,H,H,H,L,L },
	{ H,H,H,H,H,H,H,H,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,L,L,L,L,L,L,L,L },
	{ H,H,H,H,H,H,H,H,H,H },
	},

	{
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	},

	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,H,H,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,H,H,H,H,L,L},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	},

	{
	{L,L,L,L,H,H,H,H,H,H},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{H,H,L,L,L,L,H,H,L,L},
	{H,H,L,L,L,L,H,H,L,L},
	{L,H,H,L,L,L,H,H,L,L},
	{L,L,H,H,H,H,H,L,L,L},
	},

	{
	{H,H,L,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,H,H,L,L},
	{H,H,L,L,L,H,H,L,L,L},
	{H,H,L,L,H,H,L,L,L,L},
	{H,H,L,H,H,L,L,L,L,L},
	{H,H,H,H,L,L,L,L,L,L},
	{H,H,L,H,H,L,L,L,L,L},
	{H,H,L,L,H,H,L,L,L,L},
	{H,H,L,L,L,H,H,L,L,L},
	{H,H,L,L,L,L,H,H,L,L},
	},

	{
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,L,L,H,H,H,H},
	{H,H,L,H,H,H,H,L,H,H},
	{H,H,L,L,H,H,L,L,H,H},
	{H,H,L,L,H,H,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,L,L,L,L,L,H,H},
	{H,H,L,H,L,L,L,L,H,H},
	{H,H,L,L,H,L,L,L,H,H},
	{H,H,L,L,L,H,L,L,H,H},
	{H,H,L,L,L,L,H,L,H,H},
	{H,H,L,L,L,L,L,H,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,H,H,H,H,L,L},
	},

	{
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	},

	{
	{L,L,H,H,H,H,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,H,L,H,H},
	{H,H,L,L,L,L,L,H,H,L},
	{L,H,H,L,L,L,L,H,H,H},
	{L,L,H,H,H,H,H,H,L,H},
	},

	{
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,H,H,H,H,H,H,L,L},
	{H,H,L,L,H,H,L,L,L,L},
	{H,H,L,L,L,H,H,L,L,L},
	{H,H,L,L,L,L,H,H,L,L},
	{H,H,L,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{L,L,H,H,H,H,H,H,H,L},
	{L,H,H,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{L,H,H,H,H,H,H,H,L,L},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,L,H,H},
	{L,L,L,L,L,L,L,H,H,L},
	{H,H,H,H,H,H,H,H,L,L},
	},

	{
	{H,H,H,H,H,H,H,H,H,H},
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,H,H,H,H,L,L},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	{H,H,L,L,H,H,L,L,H,H},
	{H,H,L,L,H,H,L,L,H,H},
	{H,H,L,H,H,L,H,H,H,H},
	{H,H,L,H,H,L,H,H,H,H},
	{H,H,H,H,L,L,H,H,H,H},
	{H,H,H,H,L,L,H,H,H,H},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,H,H,L,L,L,L,H,H,L},
	{H,H,L,L,L,L,L,L,H,H},
	},

	{
	{H,H,L,L,L,L,L,L,H,H},
	{L,H,H,L,L,L,L,H,H,L},
	{L,L,H,H,L,L,H,H,L,L},
	{L,L,L,H,H,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	},

	{
	{H,H,H,H,H,H,H,H,H,H},
	{L,L,L,L,L,L,L,H,H,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,H,H,L,L,L,L,L,L,L},
	{H,H,L,L,L,L,L,L,L,L},
	{H,H,H,H,H,H,H,H,H,H},
	},

	{
	{L,L,L,L,H,H,H,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,L,H,H,L,L,L,L,L,L},
	{L,L,L,H,H,L,L,L,L,L},
	{L,L,L,L,H,H,H,L,L,L},
	},

	{
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	{L,L,L,L,H,H,L,L,L,L},
	},

	{
	{L,L,H,H,H,L,L,L,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,L,H,H,L,L},
	{L,L,L,L,L,H,H,L,L,L},
	{L,L,H,H,H,L,L,L,L,L},
	},

	{
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,H,H,H,L,L,L,H,H},
	{L,H,H,L,H,H,L,H,H,L},
	{H,H,L,L,L,H,H,H,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	{L,L,L,L,L,L,L,L,L,L},
	}

};

void symbol_overlay(uint8_t* image, size_t symbol_offset, size_t& x, size_t& y)
{
	const size_t width = IMG_W / 3;

	if (x + 10 > width)
	{
		x = 0;
		y += 11;
	}

	if (y + 10 > IMG_H)
		return;

	for (size_t yy = 0; yy < 10; yy++)
	{
		for (size_t xx = 0; xx < 10; xx++)
		{
			if (font_10x10[symbol_offset][yy][xx] & 0x1)
			{
				size_t image_idx = (y + yy) * IMG_W + (x + xx) * 3;

				image[image_idx + 0] = 40;		// B
				image[image_idx + 1] = 255;     // G
				image[image_idx + 2] = 40;      // R
			}
		}
	}

	x += 10;
}


static void string_overlay(uint8_t* image, const char* buf, size_t& x, size_t& y)
{
	size_t _x = x;
	size_t _y = y;

	for (size_t i = 0; buf[i] != '\0'; i++)
	{
		char curChar = buf[i];

		if (curChar == '\n')
		{
			_x = 0;
			_y += 11;
			continue;
		}

		if (curChar == '\r')
		{
			_x = 0;
			continue;
		}

		if (curChar < ' ' || curChar > '~')
			continue;

		unsigned offset = curChar - ' ';

		symbol_overlay(image, offset, _x, _y);
	}

	x = _x;
	y = _y;
}


void EasyMCU_printf(char* string, void* vmem, size_t& x, size_t& y)
{
	if (vmem)
	{
		string_overlay(reinterpret_cast<uint8_t*>(vmem), string, x, y);
	}
}

bool EasyMCU_IsKeyPressed(int key)
{
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

uint32_t EasyMCU_GetTicks()
{
	return static_cast<uint32_t>(GetTickCount64());
}

uint32_t EasyMCU_Sleep(uint32_t millis)
{
	Sleep(millis);

	return 0;
}



int EasyMCU_init(void)
{
    return 0;
}

