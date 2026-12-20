#ifndef HMH_HOST_MESSAGES_TYPES_H
#define HMH_HOST_MESSAGES_TYPES_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation
         Copyright (c) 2011 - 2016 Lantiq Beteiligungs-GmbH & Co. KG

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** @addtogroup _DATA_TYPE_DEFS_  Data Type Definitions
 *  @{
 */

/* ----- Type definitions for parameters ----- */

    /*  Message Catalog and DSL API */
	/** Data Type: 16 bit unsigned integer */
    typedef uint16 T_HMH_ParaU16;
	/** Data Type: 16 bit signed integer */
    typedef  int16 T_HMH_ParaS16;

	/** Data Type: 32 bit unsigned integer */
    typedef struct{
        /** Lower 16 bits of a 32-bit value */
        uint16  Lsw;
        /** Higher 16 bits of a 32-bit value */
        uint16  Msw;
    }T_HMH_ParaU32;

	/** Data Type: 64 bit unsigned integer */
    typedef struct
    {
        /** bit 0-15 of a 64-bit value */
        uint16   Lsw16low;
        /** bit 16-31 of a 64-bit value */
        uint16   Lsw16high;
        /** bit 32-47 of a 64-bit value */
        uint16   Msw16low;
        /** bit 48-63 of a 64-bit value */
        uint16   Msw16high;
    }T_HMH_ParaU64;
/** @} */ /* _DATA_TYPE_DEFS_ */

/* Mark: #ifndef MTK_TARGET_DSL_API */

#endif /* HMH_HOST_MESSAGES_TYPES_H */
