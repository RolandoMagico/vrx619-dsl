/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 PMI Driver, SPI Protocol
*/


#include "ifx_types.h"
#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_spi_prot.h"

#if (DSL_PMI_HAVE_SPI_MODE == 1)

#define PMI_SPI_BUF_LEN_CHECK_EXIT(BUF_LEN, REQ_BYTES) \
	if ((BUF_LEN) < (REQ_BYTES)) {return IFX_ERROR;}


/* Command Setup: indicate a read command */
#define PMI_SPI_CMD_CTRL__RD_CMD	0x1
/* Command Setup: indicate a auto-increment command */
#define PMI_SPI_CMD_CTRL__AUTO_INC	0x2
/* Command Setup: indicate a indirect command */
#define PMI_SPI_CMD_CTRL__DIRECT	0x4

/* SPI Command - read command flag */
#define PMI_SPI_CMD_BYTE__RD_CMD	0x20
/* SPI Command - auto-increment command flag */
#define PMI_SPI_CMD_BYTE__AUTO_INC	0x40
/* SPI Command - indirect command flag */
#define PMI_SPI_CMD_BYTE__DIRECT	0x80


/* To Clarify - SPI Order PMIOS_BIG_ENDIAN*/
#define PMI_SPI_ORDER	PMIOS_LITTLE_ENDIAN
#if PMIOS_BYTE_ORDER == PMI_SPI_ORDER
#	define VAL_U32_TO_U8_IDX0	0
#	define VAL_U32_TO_U8_IDX1	1
#	define VAL_U32_TO_U8_IDX2	2
#	define VAL_U32_TO_U8_IDX3	3
#else
#	define VAL_U32_TO_U8_IDX0	3
#	define VAL_U32_TO_U8_IDX1	2
#	define VAL_U32_TO_U8_IDX2	1
#	define VAL_U32_TO_U8_IDX3	0
#endif

/* U32 to U8 transfere union */
union val_u32_to_u8
{
	unsigned int val32;
	unsigned char val8[4];
};


/* Setup the SPI Half Duplex command - Send Address + Data32

   Returns
   - the number of required bytes or
   - -1 in case of error (buffer overflow)
*/
static int cmd_setup_half_dup_send_ad32(
	unsigned char *p_cmd_buf,
	unsigned int cmd_ctrl,
	unsigned int addr32,
	unsigned int data32)
{
	unsigned char cmd_byte = PMI_SPI_CMD_HALF_DUP_SEND_AD32_PAD;
	union val_u32_to_u8 spi_val;

	if (cmd_ctrl & PMI_SPI_CMD_CTRL__RD_CMD)
		{cmd_byte |= PMI_SPI_CMD_BYTE__RD_CMD;}
	if (cmd_ctrl & PMI_SPI_CMD_CTRL__AUTO_INC)
		{cmd_byte |= PMI_SPI_CMD_BYTE__AUTO_INC;}
	if (cmd_ctrl & PMI_SPI_CMD_CTRL__DIRECT)
		{cmd_byte |= PMI_SPI_CMD_BYTE__DIRECT;}
	/* take over addr[31..30] to the cmd byte */
	cmd_byte |= (unsigned char)((addr32 >> 30) & 0x00000003);
	p_cmd_buf[0] = cmd_byte;

	/* set remaining address bits + padding (Bit Enable) */
	spi_val.val32 = ((addr32 << 2) | 0x0000000F);
	p_cmd_buf[1] = spi_val.val8[VAL_U32_TO_U8_IDX3];
	p_cmd_buf[2] = spi_val.val8[VAL_U32_TO_U8_IDX2];
	p_cmd_buf[3] = spi_val.val8[VAL_U32_TO_U8_IDX1];
	p_cmd_buf[4] = spi_val.val8[VAL_U32_TO_U8_IDX0];

	/* set data */
	spi_val.val32 = data32;
	p_cmd_buf[5] = spi_val.val8[VAL_U32_TO_U8_IDX3];
	p_cmd_buf[6] = spi_val.val8[VAL_U32_TO_U8_IDX2];
	p_cmd_buf[7] = spi_val.val8[VAL_U32_TO_U8_IDX1];
	p_cmd_buf[8] = spi_val.val8[VAL_U32_TO_U8_IDX0];

	return PMI_SPI_CMD_HALF_DUP_SEND_AD32;
}

/* Setup the SPI Receive Data32 command

   Returns
   - the number of required bytes (5 bytes) or
   - -1 in case of error (buffer overflow)
*/
static int cmd_setup_full_dup_blk_send_d32(
	unsigned char *p_cmd_buf,
	unsigned int cmd_ctrl,
	unsigned int data32)
{
	unsigned char cmd_byte = PMI_SPI_CMD_FULL_DUP_BLK_SEND_D32_PAD;
	union val_u32_to_u8 spi_val;

	if (cmd_ctrl & PMI_SPI_CMD_CTRL__RD_CMD)
		{cmd_byte |= PMI_SPI_CMD_BYTE__RD_CMD;}
	if (cmd_ctrl & PMI_SPI_CMD_CTRL__AUTO_INC)
		{cmd_byte |= PMI_SPI_CMD_BYTE__AUTO_INC;}
	if (cmd_ctrl & PMI_SPI_CMD_CTRL__DIRECT)
		{cmd_byte |= PMI_SPI_CMD_BYTE__DIRECT;}

	p_cmd_buf[0] = cmd_byte;

	/* set data (dummy) */
	spi_val.val32 = data32;
	p_cmd_buf[1] = spi_val.val8[VAL_U32_TO_U8_IDX3];
	p_cmd_buf[2] = spi_val.val8[VAL_U32_TO_U8_IDX2];
	p_cmd_buf[3] = spi_val.val8[VAL_U32_TO_U8_IDX1];
	p_cmd_buf[4] = spi_val.val8[VAL_U32_TO_U8_IDX0];

	return PMI_SPI_CMD_FULL_DUP_BLK_SEND_D32;
}



/* Setup the SPI Receive Data32 command

   Returns
   - the number of required bytes (5 bytes) or
   - -1 in case of error (buffer overflow)
*/
static int cmd_setup_full_dup_req_d32(
	unsigned char *p_cmd_buf,
	unsigned int cmd_ctrl,
	unsigned int data32)
{
	unsigned char cmd_byte = PMI_SPI_CMD_FULL_DUP_REQ_D32_PAD;
	union val_u32_to_u8 spi_val;

	if (cmd_ctrl & PMI_SPI_CMD_CTRL__RD_CMD)
		{cmd_byte |= PMI_SPI_CMD_BYTE__RD_CMD;}
	if (cmd_ctrl & PMI_SPI_CMD_CTRL__AUTO_INC)
		{cmd_byte |= PMI_SPI_CMD_BYTE__AUTO_INC;}
	if (cmd_ctrl & PMI_SPI_CMD_CTRL__DIRECT)
		{cmd_byte |= PMI_SPI_CMD_BYTE__DIRECT;}
	/* take over data32[31..29] to the cmd byte */
	cmd_byte |= (unsigned char)((data32 >> 29) & 0x00000007);
	p_cmd_buf[0] = cmd_byte;

	/* set data (dummy) */
	spi_val.val32 = ((data32 << 3) & 0xFFFFFFF8);
	p_cmd_buf[1] = spi_val.val8[VAL_U32_TO_U8_IDX3];
	p_cmd_buf[2] = spi_val.val8[VAL_U32_TO_U8_IDX2];
	p_cmd_buf[3] = spi_val.val8[VAL_U32_TO_U8_IDX1];
	p_cmd_buf[4] = spi_val.val8[VAL_U32_TO_U8_IDX0];

	return PMI_SPI_CMD_FULL_DUP_REQ_D32;
}

/* Setup the SPI Receive Data32 command

   Returns
   - the number of required bytes (1 byte) or
   - -1 in case of error (buffer overflow)
*/
static int cmd_setup_full_dup_req_status(
	unsigned char *p_cmd_buf,
	unsigned int cmd_ctrl)
{
	unsigned char cmd_byte = PMI_SPI_CMD_FULL_DUP_REQ_STATUS_PAD;

	if (cmd_ctrl & PMI_SPI_CMD_CTRL__RD_CMD)
		{cmd_byte |= PMI_SPI_CMD_BYTE__RD_CMD;}
	if (cmd_ctrl & PMI_SPI_CMD_CTRL__AUTO_INC)
		{cmd_byte |= PMI_SPI_CMD_BYTE__AUTO_INC;}
	if (cmd_ctrl & PMI_SPI_CMD_CTRL__DIRECT)
		{cmd_byte |= PMI_SPI_CMD_BYTE__DIRECT;}
	p_cmd_buf[0] = cmd_byte;

	return PMI_SPI_CMD_FULL_DUP_REQ_STATUS;
}

int drv_pmi_spi_cmd_setup_send_rd32(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int src_addr32,
	unsigned int *p_recv_data_size)
{
	int retval = IFX_SUCCESS;
	unsigned int data32 = 0;
	unsigned int cmd_ctrl = PMI_SPI_CMD_CTRL__RD_CMD;

	PMI_SPI_BUF_LEN_CHECK_EXIT(buf_len, PMI_SPI_CMD_HALF_DUP_SEND_AD32);
	pmios_memset(p_cmd_buf, 0x00, PMI_SPI_CMD_HALF_DUP_SEND_AD32);

	if ((retval = cmd_setup_half_dup_send_ad32(p_cmd_buf, cmd_ctrl,
			src_addr32, data32)) == PMI_SPI_CMD_HALF_DUP_SEND_AD32)
	{
		if (p_recv_data_size)
			{*p_recv_data_size = 0;}
	}

	return retval;
}

int drv_pmi_spi_cmd_setup_send_wr32(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int dest_addr32,
	unsigned int data32,
	unsigned int *p_recv_data_size)
{
	int retval = IFX_SUCCESS;
	unsigned int cmd_ctrl = 0; /* no read, no auto inc, no direct */

	PMI_SPI_BUF_LEN_CHECK_EXIT(buf_len, PMI_SPI_CMD_HALF_DUP_SEND_AD32);
	pmios_memset(p_cmd_buf, 0x00, PMI_SPI_CMD_HALF_DUP_SEND_AD32);
	if ((retval = cmd_setup_half_dup_send_ad32(p_cmd_buf, cmd_ctrl,
			dest_addr32, data32)) == PMI_SPI_CMD_HALF_DUP_SEND_AD32)
	{
		if (p_recv_data_size)
			{*p_recv_data_size = 0;}
	}

	return retval;
}

int drv_pmi_spi_cmd_setup_recv_data32(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int *p_recv_data_size)
{
	int retval = IFX_SUCCESS;
	unsigned int data32 = 0;
	unsigned int cmd_ctrl = PMI_SPI_CMD_CTRL__RD_CMD
		| PMI_SPI_CMD_CTRL__AUTO_INC
		| PMI_SPI_CMD_CTRL__DIRECT; /* special case - trigger op without addr increment */

	PMI_SPI_BUF_LEN_CHECK_EXIT(buf_len, PMI_SPI_CMD_FULL_DUP_REQ_D32);
	pmios_memset(p_cmd_buf, 0x00, PMI_SPI_CMD_FULL_DUP_REQ_D32);
	if ((retval = cmd_setup_full_dup_req_d32(p_cmd_buf, cmd_ctrl,
			data32)) == PMI_SPI_CMD_FULL_DUP_REQ_D32)
	{
		if (p_recv_data_size)
			{*p_recv_data_size = PMI_SPI_CMD_FULL_DUP_REQ_D32_RECV;}
	}

	return retval;
}

int drv_pmi_spi_cmd_setup_recv_blk_data32(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int *p_recv_data_size)
{
	int retval = IFX_SUCCESS;
	unsigned int data32 = 0;
	unsigned int cmd_ctrl = PMI_SPI_CMD_CTRL__RD_CMD
		| PMI_SPI_CMD_CTRL__AUTO_INC; /* special case - trigger op without addr increment */

	PMI_SPI_BUF_LEN_CHECK_EXIT(buf_len, PMI_SPI_CMD_FULL_DUP_REQ_D32);
	pmios_memset(p_cmd_buf, 0x00, PMI_SPI_CMD_FULL_DUP_REQ_D32);
	if ((retval = cmd_setup_full_dup_req_d32(p_cmd_buf, cmd_ctrl,
			data32)) == PMI_SPI_CMD_FULL_DUP_REQ_D32)
	{
		if (p_recv_data_size)
			{*p_recv_data_size = PMI_SPI_CMD_FULL_DUP_REQ_D32_RECV;}
	}

	return retval;
}


int drv_pmi_spi_cmd_setup_send_blk_data32(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int data32,
	unsigned int *p_recv_data_size)
{
	int retval = IFX_SUCCESS;
	unsigned int cmd_ctrl = PMI_SPI_CMD_CTRL__AUTO_INC;

	PMI_SPI_BUF_LEN_CHECK_EXIT(buf_len, PMI_SPI_CMD_FULL_DUP_BLK_SEND_D32);
	pmios_memset(p_cmd_buf, 0x00, PMI_SPI_CMD_FULL_DUP_BLK_SEND_D32);
	if ((retval = cmd_setup_full_dup_blk_send_d32(p_cmd_buf, cmd_ctrl,
			data32)) == PMI_SPI_CMD_FULL_DUP_BLK_SEND_D32)
	{
		if (p_recv_data_size)
			{*p_recv_data_size = PMI_SPI_CMD_FULL_DUP_BLK_SEND_D32_RECV;}
	}

	return retval;
}

int drv_pmi_spi_cmd_setup_recv_status(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int *p_recv_data_size)
{
	int retval = IFX_SUCCESS;
	unsigned int cmd_ctrl = PMI_SPI_CMD_CTRL__RD_CMD | PMI_SPI_CMD_CTRL__DIRECT;

	PMI_SPI_BUF_LEN_CHECK_EXIT(buf_len, PMI_SPI_CMD_FULL_DUP_REQ_STATUS);
	pmios_memset(p_cmd_buf, 0x00, PMI_SPI_CMD_FULL_DUP_REQ_STATUS);
	if ((retval = cmd_setup_full_dup_req_status(
			p_cmd_buf, cmd_ctrl)) == PMI_SPI_CMD_FULL_DUP_REQ_STATUS)
	{
		if (p_recv_data_size)
			{*p_recv_data_size = PMI_SPI_CMD_FULL_DUP_REQ_STATUS_RECV;}
	}

	return retval;
}

/* VNX201 SPI operation busy */
#define PMI_SPI_STATUS_BUSY	0x10
/* VNX201 SPI operation aborted */
#define PMI_SPI_STATUS_ABORT	0x08
/* VNX201 SPI operation access busy */
#define PMI_SPI_STATUS_ACC_BUSY	0x04

#define PMI_SPI_STATUS_ALL \
	(PMI_SPI_STATUS_BUSY | PMI_SPI_STATUS_ABORT | PMI_SPI_STATUS_ACC_BUSY)

#define PMI_SPI_STATUS_DATA_RD \
	(PMI_SPI_STATUS_BUSY | PMI_SPI_STATUS_ABORT)


int drv_pmi_spi_status_check(
	unsigned char *p_buf_status,
	unsigned int status_len,
	unsigned int *p_status)
{
	unsigned char spi_status;

	if ((!p_buf_status) || (status_len != PMI_SPI_CMD_FULL_DUP_REQ_STATUS_RECV))
		{return IFX_ERROR;}

	/* first byte contains the status */
	spi_status = *p_buf_status & PMI_SPI_STATUS_ALL;
	if (p_status)
		{*p_status = (unsigned int)spi_status;}

	if (spi_status & PMI_SPI_STATUS_ABORT) /* operation abort */
		{return DRV_PMI_SPI_STATUS_CHECK_OP_ABORT;}

	if (spi_status) /* operation is busy (BUSY | ACC_BUSY) */
		{return DRV_PMI_SPI_STATUS_CHECK_OP_BUSY;}

	/* operation complete */
	return DRV_PMI_SPI_STATUS_CHECK_OP_DONE;
}

int drv_pmi_spi_status_data32_check(
	unsigned char *p_buf_rx,
	unsigned int buf_rx_len,
	unsigned int *p_status,
	unsigned int *p_data32)
{
	unsigned char spi_status;
	union val_u32_to_u8 spi_val;
	unsigned char *p_rd_data;

	if ((!p_buf_rx) || (buf_rx_len != PMI_SPI_CMD_FULL_DUP_REQ_D32_RECV))
		{return IFX_ERROR;}

	/* first byte contains the status */
	spi_status = *p_buf_rx & PMI_SPI_STATUS_DATA_RD;
	if (p_status)
		{*p_status = (unsigned int)spi_status;}

	if (spi_status & PMI_SPI_STATUS_ABORT) /* operation abort */
		{return DRV_PMI_SPI_STATUS_CHECK_OP_ABORT;}

	if (spi_status & PMI_SPI_STATUS_BUSY) /* operation busy */
		{return DRV_PMI_SPI_STATUS_CHECK_OP_BUSY;}

	/* operation complete --> take over data32 */
	p_rd_data = &p_buf_rx[1];
	spi_val.val8[0] = p_rd_data[VAL_U32_TO_U8_IDX3];
	spi_val.val8[1] = p_rd_data[VAL_U32_TO_U8_IDX2];
	spi_val.val8[2] = p_rd_data[VAL_U32_TO_U8_IDX1];
	spi_val.val8[3] = p_rd_data[VAL_U32_TO_U8_IDX0];

	/* remove the padding introduced with the byte aligned access
	   5 bytes: status + data[0..3] + padding (3 bits)
	*/
	if (p_data32)
	{
		*p_data32 = (
			((((unsigned int)p_buf_rx[0]) << 29) & 0xE0000000) |
			((spi_val.val32 >> 3) & 0x1FFFFFFF));
	}

	return DRV_PMI_SPI_STATUS_CHECK_OP_DONE;
}

int drv_pmi_spi_blk_status_data32_check(
	unsigned char *p_buf_rx,
	unsigned int buf_rx_len,
	unsigned int cnt_32,
	unsigned int *p_status,
	unsigned int *p_data32)
{
	unsigned char spi_status = 0;
	unsigned int i;
	union val_u32_to_u8 spi_val;
	unsigned char *p_curr = p_buf_rx, *p_rd_data;

	if ((!p_buf_rx) || (!p_data32) ||
	    (buf_rx_len < (cnt_32 * PMI_SPI_CMD_FULL_DUP_REQ_D32_RECV)) )
		{return IFX_ERROR;}

	for (i = 0; i < cnt_32; i++)
	{
		if ((spi_status = *p_curr & PMI_SPI_STATUS_DATA_RD))
			{break;}

		p_rd_data = &p_curr[1];
		spi_val.val8[0] = p_rd_data[VAL_U32_TO_U8_IDX3];
		spi_val.val8[1] = p_rd_data[VAL_U32_TO_U8_IDX2];
		spi_val.val8[2] = p_rd_data[VAL_U32_TO_U8_IDX1];
		spi_val.val8[3] = p_rd_data[VAL_U32_TO_U8_IDX0];
		*p_data32 = (
			((((unsigned int)p_curr[0]) << 29) & 0xE0000000) |
			((spi_val.val32 >> 3) & 0x1FFFFFFF));

		p_curr += PMI_SPI_CMD_FULL_DUP_REQ_D32_RECV;
		p_data32++;
	}

	if (p_status)
		{*p_status = (unsigned int)spi_status;}
	if (spi_status & PMI_SPI_STATUS_ABORT) /* operation abort */
		{return DRV_PMI_SPI_STATUS_CHECK_OP_ABORT;}
	if (spi_status & PMI_SPI_STATUS_BUSY) /* operation busy */
		{return DRV_PMI_SPI_STATUS_CHECK_OP_BUSY;}

	return DRV_PMI_SPI_STATUS_CHECK_OP_DONE;
}

int drv_pmi_spi_blk_status_check(
	unsigned char *p_buf_rx,
	unsigned int buf_rx_len,
	unsigned int cnt_32,
	unsigned int *p_status)
{
	unsigned char spi_status = 0;
	unsigned int i;
	unsigned char *p_curr = p_buf_rx;

	if ((!p_buf_rx) || (buf_rx_len < (cnt_32 * PMI_SPI_CMD_FULL_DUP_REQ_D32_RECV)))
		{return IFX_ERROR;}

	for (i = 0; i < cnt_32; i++)
	{
		if ((spi_status = *p_curr & PMI_SPI_STATUS_DATA_RD))
			{break;}
		p_curr += PMI_SPI_CMD_FULL_DUP_REQ_D32_RECV;
	}

	if (p_status)
		{*p_status = (unsigned int)spi_status;}

	if (spi_status & PMI_SPI_STATUS_ABORT) /* operation abort */
		{return DRV_PMI_SPI_STATUS_CHECK_OP_ABORT;}
	if (spi_status & PMI_SPI_STATUS_BUSY) /* operation busy */
		{return DRV_PMI_SPI_STATUS_CHECK_OP_BUSY;}

	return DRV_PMI_SPI_STATUS_CHECK_OP_DONE;
}


#endif	/* #if (DSL_PMI_HAVE_SPI_MODE == 1) */

