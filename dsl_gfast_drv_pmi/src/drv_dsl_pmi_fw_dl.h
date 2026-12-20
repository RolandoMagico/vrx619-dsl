#ifndef _DRV_DSL_PMI_FW_DL_H
#define _DRV_DSL_PMI_FW_DL_H
/****************************************************************************

         Copyright (c) 2020 - 2021, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - VRX618 FW download function.
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "ifx_types.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_api.h"

#define PMI_DEF_IMAGE_NUM	0
#define PMI_FW_FL_IMAGE_NUM	1

/** PMI FW Info Block - Location */
#define PMI_DSL_FW_INFO_BLOCK_LOCATION	0x40010000


/** "Old" PCIe boot sequence via codeswap and modem ready */
#define PMI_DSL_FW_BOOTUP_SEQ_0	0x00
/** "New" SPI/FLASH/PCIe boot sequence via boot init done, codeswap and modem ready */
#define PMI_DSL_FW_BOOTUP_SEQ_1	0x01

/** No Page request pending on FW side */
#define PMI_DSL_FW_PAGE_REQ_IDLE	0
/** Page request is currently ongoing by FW */
#define PMI_DSL_FW_PAGE_REQ_ONGOING	1
/** Page request has been executed by SW (triggers the FW to start) */
#define PMI_DSL_FW_PAGE_REQ_DONE	2

/** control struct for page request (codeswap) */
struct pmi_msg_code_page_req_s
{
	/** Byte offset from start of the Image File */
	IFX_uint32_t src_off;
	/** Absolute address on device memory */
	IFX_uint32_t dest_addr;
	/** Size of the page in Bytes */
	IFX_uint32_t page_size_byte;
};

/* ============================================================================
   Exports
   ========================================================================= */

/**
   Release the selected image from driver space.

\param
   dev_num device number.
\param
   img_num image number, selects the internal location.

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t pmi_dwld_image_release(
	const IFX_uint8_t dev_num,
	IFX_uint8_t img_num);

/**
   Setup the given image.
   - allocate memory and copy to kernel space
   - header and structure check, CRC32

\param
   img_num image number, selects the internal location.
\param
   dl_cntrl  control flags for the FW download
             0x1 skip CRC check
\param
   p_data image data.
\param
   size_byte image size.
\param
   p_fw_file_name name of the FW file to be loaded from the Kernel space
\param
   b_tranfere transfere the image into the driver space.
      0: leave it in user space.
      1: copy it into driver space.

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t pmi_dwld_image_setup(
	IFX_uint8_t img_num,
	IFX_uint_t dl_cntrl,
	IFX_uint8_t *p_data,
	IFX_uint_t size_byte,
	IFX_char_t *p_fw_file_name,
	IFX_boolean_t b_tranfere);

/**
   Uploads the default and image pages of a previous set image to the device.

\param
   p_device device context data.
\param
   img_num image number, selects the image to load.

\return
   0 success
   < 0 error occured.

*/
extern IFX_int_t pmi_dwld_image_load(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t img_num);

/** Upload a requested code page to the device

\param
   p_device device context data.
\param
   p_page_req contains the requested page info.

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t pmi_dwld_page_req_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_msg_code_page_req_s *p_page_req);

/**
   Start the given device.

\param
   p_device device context data.
\param
   img_num image number, selects the image to load.

\return
   0 success
   < 0 error occured.

*/
extern IFX_int_t pmi_dwld_device_start(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t img_num);

/**
   Return the bootup sequence of the given image

\Remarks
   The bootup sequence is defined in the image itself (product ID) and it is
   parsed in while image load and check.

\param
   p_device device context data.
\param
   img_num image number, selects the image to load.

\return
   bootup sequence on success
   < 0 error occured.
*/
extern IFX_int_t pmi_dwld_image_bootup_seq_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t img_num);

/**
   Call FW Flash file transfer procedure.

\param
   p_device device context data.
\param
   img_num image number, selects the image to flash.

\return
   0 success
   < 0 error occured.

*/
extern IFX_int_t pmi_dwld_fw_fl_transfer(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t img_num);

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_FW_DL_H */



