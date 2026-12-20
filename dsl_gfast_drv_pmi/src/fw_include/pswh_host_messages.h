#ifndef PSWH_HOST_MESSAGES_H
#define PSWH_HOST_MESSAGES_H

/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation
         Copyright (c) 2011 - 2016 Lantiq Beteiligungs-GmbH & Co. KG

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/*==============================================================================*/
/*===================== RIGEL BOOT MESSAGES ====================================*/
/*==============================================================================*/

/* #include "hmh_host_messages_defines.h" */
#include "hmh_host_messages_types.h"

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_EVT_PAGE_DOWNLOAD_REQUEST EVT_Page_Download_Request
 *  @{
 */

/** Message ID for EVT_Page_Download_Request.  */
#define PSWH_EVT_PAGE_DOWNLOAD_REQUEST 0x7F01u

/** Message properties for EVT_Page_Download_Request.  */
#define PSWH_EVT_PAGE_DOWNLOAD_REQUEST_EXTEND (PSWH_EVT_PAGE_DOWNLOAD_REQUEST | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Autonomous message requesting code pages to be loaded by the host. */
typedef struct
{
	/** Source Offset.
	Source offset of the requested page in bytes from the start of the image file.
	- Special value: FFFF FFFFH; Zero Init.
	  "Zero init" means the memory starting from DestAddress will be initialized
	  with zero for the number of bytes contained in the PageSize parameter.
	*/
	T_HMH_ParaU32 SourceOffset;
	/** Memory address in device memory in bytes */
	T_HMH_ParaU32 DestAddress;
	/** Size in bytes */
	T_HMH_ParaU32 PageSize;
} T_PSWH_EvtBootDownloadPage;

/** @} */

/* Mark: #ifndef MTK_TARGET_DSL_API */

/* Mark: #ifndef MTK_TARGET_DSL_API */

#endif  /* #ifndef PSWH_HOST_MESSAGES_H */

