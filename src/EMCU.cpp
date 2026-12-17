#include <Windows.h>
#include <stdint.h>
#include <string.h>

#include "EMCU.h"

#define IMG_W VMEM_STRIDE
#define IMG_H VMEM_HEIGHT

#include "mem.h"

#include <stdint.h>
#include <string.h>


#define H 1
#define L 0
#define IMG_W VMEM_STRIDE
#define IMG_H VMEM_HEIGHT

static const uint8_t _font[95][10][10] =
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
	const auto font_10x10 = _font;

	const size_t width = IMG_W / 3;

	if (x + 10 > width)
	{
		x = 0;
		y += 11;
	}

	if (y + 10 > IMG_H)
		return;

	for (size_t yy = 0; yy < 5; yy++)
	{
		for (size_t xx = 0; xx < 5; xx++)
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

void EMCU_printf(char* string, void* vmem, size_t& x, size_t& y)
{
	if (vmem)
	{
		string_overlay(reinterpret_cast<uint8_t*>(vmem), string, x, y);
	}
}

bool EMCU_IsKeyPressed(int key)
{
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

uint32_t EMCU_GetTicks()
{
	return static_cast<uint32_t>(GetTickCount64());
}

uint32_t EMCU_Sleep(uint32_t millis)
{
	Sleep(millis);

	return 0;
}

void EMCU_ReceiveSerialByte(uint8_t byte_rx)
{
	extern void mem_enqueue_uart_rx(uint8_t byte_rx);
	mem_enqueue_uart_rx(byte_rx);
}

uint8_t EMCU_TransmitSerialByte(bool* readDone)
{
	extern uint8_t mem_dequeue_uart_tx(bool*);
	return mem_dequeue_uart_tx(readDone);
}

uint8_t EMCU_UartRxAvailable()
{
	extern uint8_t mem_uart_pending_bytes_rx();
	return mem_uart_pending_bytes_rx();
}

uint8_t EMCU_UartTxAvailable()
{
	extern uint8_t mem_uart_pending_bytes_tx();
	return mem_uart_pending_bytes_tx();
}

void EMCU_SetPadButtonsState(psx_pad_buttons_t buttons_state)
{
	extern void mem_set_psx_pad_buttons_state(uint16_t buttons_state);
	mem_set_psx_pad_buttons_state(static_cast<uint16_t>(buttons_state));
}

psx_pad_buttons_t EMCU_GetPadButtonsState()
{
	extern uint16_t mem_get_psx_pad_buttons_state();
	return static_cast<psx_pad_buttons_t>(mem_get_psx_pad_buttons_state());
}



int EMCU_init(emem_elf_hdr_t* firmware)
{
	mem_init();
	cpu_init();

	if (firmware != NULL)
	{
		mem_program(firmware);
	}

    return 0;
}
