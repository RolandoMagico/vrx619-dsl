#ifndef _DRV_DSL_VRX618_DP_IF_H
#define _DRV_DSL_VRX618_DP_IF_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL G.Fast VRX618 Datapath Driver - datapath driver interface
*/

#ifdef __cplusplus
extern "C"
{
#endif

/** Device name */
#define DRV_DSL_DP_DEV_NAME	"dsl_dp"
/** Device control prefix */
#define DRV_DSL_DP_DEV_NAME_PREFIX	"dev"
/** Driver name */
#define DRV_DSL_DP_DRV_NAME	"dsl_vrx618_dp"


/** Forward declaration - defines the internaly used Driver Context */
typedef struct dsl_dp_plat_ctx_s dsl_dp_plat_ctx_t;

/** Load a FW file
   OS and System specific function

\param
   dev_num  device number
\param
   p_dir_name  points to the directory name
\param
   p_file_name  points to the file name
\param
   fullname_len  length of the full name buffer
\param
   p_full_name  buffer to keep the full file name
\param
   p_data_len  returns the number of loaded data [byte]
\param
   pp_data  points to the loaded data

\return
   0: success
   <0: error
*/
extern int dsl_dp_fw_file_load(
	const unsigned int dev_num,
	const char *p_dir_name,
	const char *p_file_name,
	const unsigned int fullname_len,
	char *p_full_name,
	unsigned int *p_data_len,
	unsigned char **pp_data);


/** Release previous loaded FW file
   OS and System specific function

\param
   p_full_name  buffer to keep the full file name
\param
   p_data_len  returns the number of loaded data [byte]
\param
   pp_data  points to the loaded data

\return
   0: success
   <0: error
*/
extern int dsl_dp_fw_file_release(
	char *p_full_name,
	unsigned int *p_data_len,
	unsigned char **pp_data);

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_IF_H */


