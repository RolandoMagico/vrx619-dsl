#ifndef _DRV_DSL_PMI_INTERFACE_H
#define _DRV_DSL_PMI_INTERFACE_H
/****************************************************************************

         Copyright (c) 2020 - 2021, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Interface to user application of the Phy Management Interface (PMI) Driver
*/

#ifdef __cplusplus
extern "C"
{
#endif

#include "drv_dsl_pmi_ioctl.h"

/** \defgroup DRV_PMI_IOCTL VRX618 DSL PMI Driver Interface
    This chapter describes the entire interface of the DSL PMI Device Driver

   To set up and bring up a VRX618 device, some basic driver and device settings are
   required. Therefore, the driver interface provides the corresponding functions.
   A function call will fail (rejected) if the driver is not yet in the required state.

   The functions are split into operation groups:
   - Driver Config State - ioctl functions to configure the driver itself and the device
   - Device Config State - ioctl functions to configure and control the VRX618 device (HW access required)
   - Device Operation State - ioctl functions used for normal operation (running FW required)
   - Debug and test functions

  @{  */

/** \defgroup DRV_PMI_COMMON Driver Configuration Functions
   This group contains all the functions which can be used if the driver is in the
   Driver Config State. These are all the functions to set up the driver itself,
   to do the basic driver configuration and to configure a device.
   After the driver installation (module create), the driver is empty and only one
   device entry is available for configuration  ("/dev/pmi_0_0").
   For the bring up, a basic driver setup is first required in which the number
   of used devices is set. Based on this information the driver allocates and creates
   the rest of the device entries.

   The basic driver setup can be done only once at the beginning. After the setup the
   driver marks his configuration as "locked".

\todo Update Docu - physical base addr, dev access

   The driver will go into the Device Config State if hardware access to the device
   is established. Therefore, at least the physical base address of the MEI register
   block and the IRQ are required to allow device access.

   The basic device setup can be done only once per device.
*/

/** \defgroup DRV_PMI_DEV_COMMON Device Configuration Functions
   This group contains functions which can be used if the driver is in the
   Device Config State. These are functions needed to control the device, such as reset,
   firmware download, and setup of the autonomous message handling.

   The driver will go into the Device Operation State after a successful FW download.
*/

/** \defgroup DRV_PMI_OP_COMMON Device Operation Functions
   This group contains all the functions which can be used if the driver is in the
   Device Operation State.
   These are all the functions used during normal operation for message send and receive.
*/

/** \defgroup DRV_PMI_DEBUG Debug Functions
   This group contains additional debug features, low-level access
   and special functions not needed by the standard user.
*/


/** \defgroup DRV_PMI_DP Datapath Driver Access Functions
   This group contains functions to access the datapath driver.
   The datapath driver is another driver running on the system and is responsible
   to setup the traffic. The access is required to:
   - bring-up the datapath driver into operation state
   - signal the xDSL/G.Fast line state (showtime)
*/

/** \defgroup DRV_PMI_DRR Dynamic Rate Reporting (currently Datapath Driver) Access Functions
   This group contains functions to access the DRR feature (in datapath driver).
   The DRR feature in introduced in Add-on manner in datapath driver and is responsible
   for reporting Queue Fill Levels to CO. The access is required to:
   - enable/disable reporting the Queue Fill Levels
   - control reporting period (refresh rate)
*/

/** \defgroup DRV_PMI_EOC_TFW EOC Transparent Forwarding for G.Fast Annes-S

   To support the G.Fast Annex-S EOC datagrams have to be forwarded from the
   remote CO side to the local side.
   To fulfil the required timing requirements the incoming datagrams are forwarded
   directly from the VRX618 FW to the PMI Driver via the mailbox message interface.
   Because a VRX618 message can not forward a max datagram with one message the
   PMI driver filters out the upcoming datagrams within an internal buffer to reduce
   the user to kernel operations. The upper layer SW can read out the collected
   datagrams with one operation.
   The TFW feature is not enabled per default. The setup and the readout of the data
   has to be done via the corresponding ioctl commands.
*/

/**@}*/


/* ==========================================================================
   Driver defines and features
   ========================================================================== */

/** DSL PMI Driver Interface - Revision */
#define DRV_DSL_PMI_IF_VERSION_REVISION  0x00

/** DSL PMI Driver Interface - Feature */
#define DRV_DSL_PMI_IF_VERSION_FEATURE  0x00

/** DSL PMI Driver Interface - Step */
#define DRV_DSL_PMI_IF_VERSION_STEP  0x02

/** DSL PMI Driver Interface Version */
#define DRV_DSL_PMI_IF_VERSION \
		(  (DRV_DSL_PMI_IF_VERSION_REVISION << 16) \
		 ||(DRV_DSL_PMI_IF_VERSION_FEATURE  << 8) \
		 ||(DRV_DSL_PMI_IF_VERSION_STEP) )

/**
   Version check - equal or greater than given version.
   The revision number must match and
     --> feature number must be greater or
     --> step number must be greater if feature is the same.
*/
#define DRV_DSL_PMI_IF_VERSION_CHECK(revision, feature, step) \
			(   (DRV_DSL_PMI_IF_VERSION_REVISION == revision) \
			 && (   (DRV_DSL_PMI_IF_VERSION_FEATURE > feature) \
			     || ((DRV_DSL_PMI_IF_VERSION_FEATURE == feature) && (DRV_DSL_PMI_IF_VERSION_STEP >= step)) ))


/** The driver supports driver autonomous messages */
#define DRV_DSL_PMI_IF_HAVE_DRV_EVT_MSG		0
/** The driver supports parallel firmware download */
#define DRV_DSL_PMI_IF_HAVE_PARALLEL_FW_DL	0
/** The driver supports FW Debug Streams */
#define DRV_DSL_PMI_IF_HAVE_DEBUG_STREAMS	1
/** The driver supports bonding */
#define DRV_DSL_PMI_IF_HAVE_BONDING		1
/** The driver supports datapath driver access */
#define DRV_DSL_PMI_IF_HAVE_DP_ACCESS		1
/** The driver supports DP access - TC Mode setup */
#define DRV_DSL_PMI_IF_HAVE_DP_ACCESS_TC_MODE	1
/** The driver supports Dynamic Rate Reporting Access */
#define DRV_DSL_PMI_IF_HAVE_DRR_ACCESS		1
/** The driver supports FW Debug Buffers */
#define DRV_DSL_PMI_IF_HAVE_FW_DBG_BUF		1
/** The driver supports EOC Transparant Forwarding - datagram handling */
#define DRV_DSL_PMI_IF_EOC_TFW_DATAGRAM		1


/** The driver supports send and receive of messages which have a byte length
   Keep in mind:
   The message buffer provided by the user must be at least 16bit aligned.
   This is required because of the different byte location on big and little
   endian systems */
#define DRV_DSL_PMI_IF_HAVE_BYTE_MSG_LEN	1

/** Device name */
#define DRV_DSL_PMI_NAME  "dsl_pmi"
/** Device control prefix */
#define DRV_DSL_PMI_DEV_NAME_PREFIX  "dev"

/* ==========================================================================
   Common defines
   ========================================================================== */

/*
   Define DSL PMI debug levels for ioctl interface
*/

#ifndef DSL_PMI_PRN_OFF
/** Debug level OFF, no printouts */
#	define DSL_PMI_DBG_LEVEL_OFF	4
#else
#	define DSL_PMI_DBG_LEVEL_OFF	DSL_PMI_PRN_OFF
#endif

#ifndef DSL_PMI_PRN_HIGH
/** Debug level HIGH, printout errors and important single events */
#	define DSL_PMI_DBG_LEVEL_HIGH	3
#else
#	define DSL_PMI_DBG_LEVEL_HIGH	DSL_PMI_PRN_HIGH
#endif

#ifndef DSL_PMI_PRN_NORMAL
/** Debug level NORMAL, printout error and single events */
#	define DSL_PMI_DBG_LEVEL_NORMAL	2
#else
#	define DSL_PMI_DBG_LEVEL_NORMAL	DSL_PMI_PRN_NORMAL
#endif

#ifndef DSL_PMI_PRN_LOW
/** Debug level LOW, print out all information (for detailed debugging) */
#	define DSL_PMI_DBG_LEVEL_LOW	1
#else
#	define DSL_PMI_DBG_LEVEL_LOW	DSL_PMI_PRN_LOW
#endif

/** Debug Control - enable PID trace (see instance data) */
#define DSL_PMI_DEBUG_CONTROL_INST_PID		0x00000001
/** Debug Control - enable task name trace (see instance data) */
#define DSL_PMI_DEBUG_CONTROL_INST_TNAME	0x00000002
/** Debug Control - enable linux function trace */
#define DSL_PMI_DEBUG_CONTROL_FCT_TRACE		0x00000010

/* ==========================================================================
   Argument structs for ioctl system call (device)
   ========================================================================== */

/** States of the DSL PMI driver device control data. */
enum dsl_pmi_device_cfg_state_e
{
   /** Initial state after memory allocation */
   e_dsl_pmi_device_cfg_state_initial = 0,
   /** Device Out of Order  (HW error, IRQ protection, plugged out) */
   e_dsl_pmi_device_cfg_state_dev_ooo,
   /** Driver Config Done, HW access still not configured */
   e_dsl_pmi_device_cfg_state_drv_init,
   /** Device Config Done, HW access configured */
   e_dsl_pmi_device_cfg_state_dev_init,
   /** Device Config Done and Device HW Detected */
   e_dsl_pmi_device_cfg_state_dev_up,
   /** Device DSP Running */
   e_dsl_pmi_device_cfg_state_dev_run,
   /** Device FW Up and Running (Operation) */
   e_dsl_pmi_device_cfg_state_dev_op,
   /** Device in Reset */
   e_dsl_pmi_device_cfg_state_dev_reset
};

#define DSL_PMI_DEVICE_CFG_STATE_FIRST	e_dsl_pmi_device_cfg_state_initial
#define DSL_PMI_DEVICE_CFG_STATE_LAST	e_dsl_pmi_device_cfg_state_dev_reset

/** State names of the DSL PMI device driver */
#define DSL_PMI_DEVICE_CFG_STATE_STR \
	{"INITIAL", "OoO", "DRV_INIT", "DEV_INIT", "DEV_UP", "DEV_RUN", "DEV_OP", "DEV_RST"}

/** States of the device HW interface. */
enum dsl_pmi_device_if_cfg_state_e
{
	/** PMI interface still not init */
	e_dsl_pmi_if_init = 0,
	/** PMI interface is down */
	e_dsl_pmi_if_down = 1,
	/** PMI interface is up */
	e_dsl_pmi_if_up = 2
};

/** State names of the device HW interface (PMI) */
#define DSL_PMI_DEVICE_IF_CFG_STATE_STR {"INIT", "DOWN", "UP"}

/**
   Supported device register blocks (used for register access).
*/
enum dsl_pmi_device_reg_type_e
{
	/** Device Reset register block        (BASE_ADDR:  0x00008000) */
	e_dsl_pmi_reg_type_reset = 0,
	/** Device Host Control register block (BASE_ADDR:  0x00010000) */
	e_dsl_pmi_reg_type_hostctrl = 1,
	/** Device E-Fuse register block       (BASE_ADDR:  0x00018000) */
	e_dsl_pmi_reg_type_efuse = 2,
	/** Device GPIO register block         (BASE_ADDR:  0x00020000) */
	e_dsl_pmi_reg_type_gpio = 3,
	/** Device GPIO bit set register block (BASE_ADDR:  0x00020040) */
	e_dsl_pmi_reg_type_gpio_bset = 4,
	/** Device Pad Control register block  (BASE_ADDR:  0x00025000) */
	e_dsl_pmi_reg_type_padctrl = 5,
	/** Device MDI register block PSS[0]   (BASE_ADDR:  0x00B00000) */
	e_dsl_pmi_reg_type_mdi0 = 6,
	/** Device MDI register block PSS[1]   (BASE_ADDR:  0x00B08000) */
	e_dsl_pmi_reg_type_mdi1 = 7,
	/** Device PSS control register block  (BASE_ADDR:  0x00F10200) */
	e_dsl_pmi_reg_type_pss_gpr = 8
};
#define DSL_PMI_IOCTL_DEV_REG_TYPE_FIRST	e_dsl_pmi_reg_type_reset
#define DSL_PMI_IOCTL_DEV_REG_TYPE_LAST		e_dsl_pmi_reg_type_pss_gpr

/** State names of the device register types */
#define DSL_PMI_DEVICE_REG_TYPE_STR {"RESET", "HOST", "EFUSE", "GPIO", "GPIO_BSET", "PAD", "MDI0", "MDI1", "PSS_GPR"}


/** PCIe interface control */
enum dsl_pmi_ioctl_pcie_if_cntrl_e
{
	/** Disable (down) PCIe interface user */
	e_dsl_pmi_pci_if_user_down = 0,
	/** Enable (up) PCIe interface user */
	e_dsl_pmi_pci_if_user_up = 1
};

/** Driver reset modes */
enum dsl_pmi_ioctl_reset_mode_e
{
	/** Reset activate and then deactivate */
	e_dsl_pmi_reset = 0,
	/** Reset activate */
	e_dsl_pmi_reset_activate = 1,
	/** Reset deactivate */
	e_dsl_pmi_reset_deactivate = 2
};

/** Data control structure for all ioctl() calls */
struct dsl_pmi_ioctl_cntrl_s
{
	/** Error code */
	int nerror;
	/** Length of data in bytes */
	unsigned int nlength;
};

/** Get the driver return/error code */
struct dsl_pmi_ioctl_drv_retcode_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** Driver return code */
	int retcode;
	/** Buffer size */
	unsigned int bufsize;
	/** User buffer to return the error/retcode string */
	char *p_buffer;
};

/** Get the driver version string */
struct dsl_pmi_ioctl_drv_version_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** Version string */
	char versionstr[64];
	/** Driver version id (hex) */
	unsigned int versionid;
};

/** Set the PCIe Interface data from outside
\remarks
   For testing only, normaly the data will be received from the PCIe Endpoint Driver.
   Linux: Platform Device / Platform driver
*/
struct dsl_pmi_ioctl_pcie_if_data_set_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** selects the PCIE interface */
	unsigned int pcie_devif_num;
	/** Physical base address of the device
	    (will be removed, use the pointer version) */
	unsigned int phy_addr;
	/** Physical base address of the device */
	unsigned int *p_phy_addr;
	/** Size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** Virtual base address of the device
	    (will be removed, use the pointer version) */
	unsigned int virt_addr;
	/** Virtual base address of the device */
	unsigned int *p_virt_addr;
	/** Used IRQ */
	unsigned int irq;
	/** PCIe vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe device ID */
	unsigned int pci_device_id;
};

/** Returns the PCIe Interface data
\remarks
   Normaly the data will be received from the PCIe Endpoint Driver.
   Linux: Platform Device / Platform driver
*/
struct dsl_pmi_ioctl_pcie_if_data_get_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** selects the PCIE interface */
	unsigned int pcie_devif_num;

	/** Data set control flags
	    - Bit[0]: Data are valid.
	    - Bit[1]: Data are set from PMI driver (user ioctl).
	    - Bit[2]: ioremap was done by the PMI driver (not by the PCIe EP).
	    - Bit[4]: bonding support (2 user of the same interface) */
	unsigned int ctrl_flags;
	/** Use count, how much devices are using this data set */
	unsigned int use_count;

	/** Physical base address of the device
	    (will be removed, use the pointer version) */
	unsigned int phy_addr;
	/** Physical base address of the device */
	unsigned int *p_phy_addr;
	/** Size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** Virtual base address of the device
	    (will be removed, use the pointer version) */
	unsigned int virt_addr;
	/** Virtual base address of the device */
	unsigned int *p_virt_addr;
	/** Used IRQ */
	unsigned int irq;
	/** PCIe vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe device ID */
	unsigned int pci_device_id;
};


/** Set the driver config data */
struct dsl_pmi_ioctl_drv_config_set_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Used number of devices */
	unsigned char n_used_devices;
	/** Ioctl driver interface - last entry */
	int drvcmd_last;
	/** Ioctl device interface - last entry */
	int devcmd_last;
	/** Ioctl operation interface - last entry */
	int opcmd_last;
	/** Ioctl datapath interface - last entry */
	int dpcmd_last;
	/** Ioctl drr interface - last entry */
	int drrcmd_last;
};

/* Feature overview:
   b 0011 0111 0011 0111 0001 0011 0111 0111
       ||  |||   ||  |||    |   ||  |||  ||+--> err print
       ||  |||   ||  |||    |   ||  |||  |+---> dbg print
       ||  |||   ||  |||    |   ||  |||  +----> msg dump
       ||  |||   ||  |||    |   ||  |||
       ||  |||   ||  |||    |   ||  ||+-------> statistics
       ||  |||   ||  |||    |   ||  |+--------> error string
       ||  |||   ||  |||    |   ||  +---------> msg time
       ||  |||   ||  |||    |   ||
       ||  |||   ||  |||    |   |+--> builtin tests
       ||  |||   ||  |||    |   +---> event insert
       ||  |||   ||  |||    |
       ||  |||   ||  |||    +-------> tfw support
       ||  |||   ||  |||
       ||  |||   ||  |||
       ||  |||   ||  ||+--> dbg streams
       ||  |||   ||  |+---> dbg buffer
       ||  |||   ||  +----> flash programming (spi mode)
       ||  |||   ||
       ||  |||   |+-------> DP Access
       ||  |||   +--------> DDR Access
       ||  |||
       ||  |||
       ||  ||+--> PCI Access Mode
       ||  |+---> SPI Access Mode
       ||  +----> Flash Access Mode
       ||
       |+-------> Direct Access
       +--------> FTDI Access
*/

/** Set if ERROR printouts are enabled
   (see compile option "ERROR_PRINT") */
#define DSL_PMI_DRV_FEATURE_ERR_PRINT	0x00000001
/** Set if DEBUG printouts are enabled
   (see compile option "DEBUG_PRINT") */
#define DSL_PMI_DRV_FEATURE_DBG_PRINT	0x00000002
/** Set if MSG Dump is enabled
   (see compile option "DEBUG_PRINT") */
#define DSL_PMI_DRV_FEATURE_MSG_DUMP	0x00000004

/** Set if STATISTICS are enabled
   (see compile option "DSL_PMI_SUPPORT_STATISTICS") */
#define DSL_PMI_DRV_FEATURE_STATISTICS	0x00000010
/** Set if ERROR Strings are enabled
   (see compile option "DSL_PMI_SUPPORT_ERROR_STR") */
#define DSL_PMI_DRV_FEATURE_ERROR_STR	0x00000020
/** Set if Message Timer is enabled
   (see compile option "DSL_PMI_SUPPORT_MSG_TIME") */
#define DSL_PMI_DRV_FEATURE_MSG_TIME	0x00000040

/** Set if BUILTIN Tests are enabled
   (see compile option "DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS") */
#define DSL_PMI_DRV_FEATURE_BUILTIN_TESTS	0x00000100
/** Set if Event Insert feature is enabled
   (see compile option "DSL_PMI_SUPPORT_EVT_INSERT") */
#define DSL_PMI_DRV_FEATURE_EVT_INSERT		0x00000200

/** Set if Transparent Forwarding (TFW) feature is enabled
   (see compile option "DSL_PMI_SUPPORT_TFW") */
#define DSL_PMI_DRV_FEATURE_TFW		0x00001000

/** Set if Debug Streams are enabled
   (see compile option "DSL_PMI_SUPPORT_DBG_STREAMS") */
#define DSL_PMI_DRV_FEATURE_DBG_STREAMS	0x00010000
/** Set if FW Debug Buffer feature is enabled
   (see compile option "DSL_PMI_SUPPORT_FW_DBG_BUF") */
#define DSL_PMI_DRV_FEATURE_FW_DBG_BUF	0x00020000
/** Set if FLash Programming feature is enabled (SPI/Flash mode)
   (see compile option "DSL_PMI_SUPPORT_FLASH_PROGRAMMING") */
#define DSL_PMI_DRV_FEATURE_FLASH_PROGR	0x00040000

/** Set if Datapath Access is enabled
   (see compile option "DSL_PMI_SUPPORT_DP_ACCESS") */
#define DSL_PMI_DRV_FEATURE_DP_ACCESS	0x00100000
/** Set if DRR Access is enabled
   (see compile option "DSL_PMI_SUPPORT_DRR_ACCESS") */
#define DSL_PMI_DRV_FEATURE_DRR_ACCESS	0x00200000
/** Set if Linux Thermal-Zone support is enabled
    (see compile option PMI_SUPPORT_THERMAL_SET) */
#define DSL_PMI_DRV_FEATURE_SUPPORT_THERMAL 0x00400000
/** Set if driver is compiled for PCI access mode
   (see compile option "DSL_PMI_HAVE_PCIE_MODE") */
#define DSL_PMI_DRV_FEATURE_PCI_ACCESS_MODE	0x01000000
/** Set if driver is compiled for SPI access mode
   (see compile option "DSL_PMI_HAVE_SPI_MODE") */
#define DSL_PMI_DRV_FEATURE_SPI_ACCESS_MODE	0x02000000
/** Set if driver is compiled for FLASH access mode
   (see compile option "DSL_PMI_HAVE_FLASH_MODE") */
#define DSL_PMI_DRV_FEATURE_FLASH_ACCESS_MODE	0x04000000

/** Set if driver is compiled for SPI DIRECT access (Linux)
   (see compile option "DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT") */
#define DSL_PMI_DRV_FEATURE_SPI_ACCESS_DIRECT	0x10000000
/** Set if driver is compiled for SPI FTDI access (WIN32)
   (see compile option "DSL_PMI_SUPPORT_SPI_ACCESS_FTDI") */
#define DSL_PMI_DRV_FEATURE_SPI_ACCESS_FTDI	0x20000000

/** Get the driver config data */
struct dsl_pmi_ioctl_drv_config_get_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** Contains the supported features */
	unsigned int  features;
	/** After basic initialization, the driver will lock the configuration. */
	unsigned char locked;
	/** Max. number of devices */
	unsigned char n_max_devices;
	/** Default number of devices */
	unsigned char n_default_devices;
	/** used Number of devices */
	unsigned char n_used_devices;
};

/** Ioctl structure for setting the driver debug level
*/
struct dsl_pmi_ioctl_drv_dbg_level_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** New debug level to set */
	unsigned int level;
};

/** Ioctl structure to set/get global settings (used for debugging)
*/
struct dsl_pmi_ioctl_glb_config_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** Msg Handling: block timeout */
	unsigned int to_block;
	/** Msg Handling:  message send timeout */
	unsigned int to_msg_send_ms;
	/** FW Download: FW init timeout. */
	unsigned int to_fw_init_ms;
	/** Sleep handling: minimal sleep Cycle time for sleep handling */
	unsigned int ct_sleep_ms;
	/** Periodic Task: task Cycle time */
	unsigned int ct_ptask_ms;
	/** Reset: Wait time after MEI reset */
	unsigned int wt_rst_ms;
	/** Msg Trace: [misc] [EVT] [Rd CMD] [Wr Cmd] */
	unsigned int mtrace;
	/** force device type behaviour */
	unsigned int force_dev_type;
	/** OSCCFG value */
	unsigned int osccfg;
	/** mailbox descriptor location */
	unsigned int mbox_desc_locaction;
	/** P0 start address */
	unsigned int p0_start_address;
	/** FW Download control */
	unsigned int fwdl_control;
};

/** Bonding device type - Master, Bit0 */
#define DSL_PMI_IOCTL_DEV_CONFIG_BND_MASTER	0x00000001
/** Bonding device type - Slave, Bit1 */
#define DSL_PMI_IOCTL_DEV_CONFIG_BND_SLAVE	0x00000002
/** Collect the Bonding device types */
#define DSL_PMI_IOCTL_DEV_CONFIG_BND_TYPES \
	(DSL_PMI_IOCTL_DEV_CONFIG_BND_MASTER | DSL_PMI_IOCTL_DEV_CONFIG_BND_SLAVE)

#define DSL_PMI_IOCTL_DEV_CONFIG_BND_PARTNER	0xFFFF0000


/** Set/get the device configuration (default mode MEI)
\remark
   The device config settings can be set only once after an open device and
   should be the first action.
   Without an initial ioctl (..., FIO_DSL_PMI_DEV_CONFIG_SET, ...), the device
   cannot work.
*/
struct dsl_pmi_ioctl_dev_config_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** PCIe device Interface - selects the device */
	unsigned int pcie_devif_num;
	/** Out: Base address of the devcie interface */
	unsigned int base_addr;
	/** Used IRQ (IRQ or polling mode) */
	unsigned int n_irq;
	/** If the device is already running, try to go into the online state */
	unsigned int autostart;
	/** Bonding
	   0x00000001 device is bonding master
	   0x00000002 device is bonding slave
	   0xFFFF0000 bonding partner device number */
	unsigned int bnd_info;
};



/** Ioctl structure to set/get device control settings (used for debugging)
*/
struct dsl_pmi_ioctl_dev_control_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** Msg Tracer: controls the message tracer
	   0xMMEERRWW: MM=Misc EE=EVT RR=RdCMD WW=WrCMD
	   MISC: Bit[7]=OFF
	         Bit[3-0]=Format (0=Msg, 1=RAW, 2=Py, 3=control_ive
	   MSG: EVT, RD/WR CmMD
	         Bit[7]=Payload, [5]=ACK, [4]=CMD
	         Bit[2-0]=Debug Level
	*/
	unsigned int mtrace;
};

/**
   DSL PMI driver and device status
*/
struct dsl_pmi_ioctl_dev_status_s
{
	/** cCntrol struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Device number */
	unsigned int dev_num;
	/** Driver init state */
	enum dsl_pmi_device_cfg_state_e devstate ;
	/** Device interface state */
	enum dsl_pmi_device_if_cfg_state_e ifstate;
	/** Power Down state */
	unsigned int pd_cntrl;
	/** Chip ID */
	unsigned int chip_id;
	/** Device bootmode */
	unsigned int bootmode;
	/** Device to host mailbox locaction */
	unsigned int d2h_mbox_addr;
	/** Device to host mailbox size */
	unsigned int d2h_mbox_size;
	/** Host to device mailbox locaction */
	unsigned int h2d_mbox_addr;
	/** Host to device mailbox size */
	unsigned int h2d_mbox_size;
};

/**
   DSL PMI device warmstart
*/
struct dsl_pmi_ioctl_dev_warmstart_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Driver init state */
	enum dsl_pmi_device_cfg_state_e devstate ;
};


/** HW Config: delay range 0 - 3500ps */
#define FIO_DSL_PMI_ICB_CNTRL_DELAY_PS_MAX	3500
/** HW Config: delay steps 100ps */
#define FIO_DSL_PMI_ICB_CNTRL_DELAY_PS_STEP	100

/** Skip ICB Link setup TX delay config write */
#define FIO_DSL_PMI_ICB_CNTRL_TX_DEL_CFG_WR_SKIP	0x00000001
/** Skip ICB Link setup RX delay config write */
#define FIO_DSL_PMI_ICB_CNTRL_RX_DEL_CFG_WR_SKIP	0x00000002
/** Skip ICB Link setup clock enable */
#define FIO_DSL_PMI_ICB_CNTRL_CLK_ENABLE_SKIP		0x00000004
/** HW config: FCSI reset skip */
#define FIO_DSL_PMI_ICB_CNTRL_FCSI_RST_SKIP		0x00000008
/** HW config: Slave reset skip (GPIO) */
#define FIO_DSL_PMI_ICB_CNTRL_SLAVE_RST_SKIP		0x00000010

/** Ignore Link-Up check - mark ICB link as up on master side */
#define FIO_DSL_PMI_ICB_CNTRL_FORCE_ICB_LINK_UP		0x00000020
/** HW config: FCSI clock setup - select parallel termination (internal/external) */
#define FIO_DSL_PMI_ICB_CNTRL_CLK_INT_TERM		0x00000100

/** Operation: do an update of the TX/RX Delays on the HW
   - only on the master
   - master must be at least in state "dev_up" */
#define FIO_DSL_PMI_ICB_CNTRL_SET_RX_TX_DELAYS		0x00010000

/** Provides the ICB configuration for startup and HW settings
   In bonding mode the settings are used after power up and reset.
*/
struct dsl_pmi_ioctl_icb_config_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** startup and link control */
	unsigned int icb_cntrl;
	/** link up timeout [ms] */
	unsigned int icb_linkup_tout_ms;
	/** ICB link - TX delay [ps], Range: 0 - 3500, steps: 100ps */
	unsigned int icb_tx_del_ps;
	/** ICB link - RX delay [ps], Range: 0 - 3500, steps: 100ps*/
	unsigned int icb_rx_del_ps;
};


/** Bonding setup - ICB link status TX */
#define DSL_PMI_IOCTL_ICB_LINK_TX_STAT		0x00000001
/** Bonding setup - ICB link status RX */
#define DSL_PMI_IOCTL_ICB_LINK_RX_STAT		0x00000002
/** Bonding setup - Master config - bonding enabled */
#define DSL_PMI_IOCTL_ICB_MASTER_BND_ENABLE	0x00000001
/** Bonding setup - Master config - bonding address phase */
#define DSL_PMI_IOCTL_ICB_MASTER_BND_ADDR_PHASE	0x00000002

/** Processor Sub System status */
struct dsl_pmi_ioctl_icb_status_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Bonding master device number */
	unsigned int dev_num_master;
	/** Bonding slave device number */
	unsigned int dev_num_slave;
	/** current status of the ICB link
	    - TX link up
	    - RX link is up */
	unsigned int icb_link_status;
	/** current status of the ICB config (master)
	    - Master Bonding Enabled
	    - Master Bonding Address Phase */
	unsigned int icb_master_status;
	/** current status of the ICB config (slave)
	    - Slave: APBAR */
	unsigned int icb_slave_status;
};

/** States of the Processor Sub System. */
enum dsl_pmi_ioctl_pss_state_e
{
	/** PSS State UNKNOWN */
	e_dsl_pmi_pss_state_unknown = 0,
	/** PSS in HALT mode */
	e_dsl_pmi_pss_state_halt,
	/** PSS in RUN mode */
	e_dsl_pmi_pss_state_run
};
#define DSL_PMI_PSS_STATE_FIRST	e_dsl_pmi_pss_state_unknown
#define DSL_PMI_PSS_STATE_LAST	e_dsl_pmi_pss_state_run
/** State names of the DSL PMI device driver */
#define DSL_PMI_PSS_STATE_STR \
	{"UNKNOWN", "HALT", "RUN"}

/** Processor Sub System info */
struct dsl_pmi_pss_info_s
{
	/** PSS state */
	enum dsl_pmi_ioctl_pss_state_e e_pss_state;
};

/** Processor Sub System status */
struct dsl_pmi_ioctl_pss_status_s
{
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Status information from PSS 0 */
	struct dsl_pmi_pss_info_s pss0_info;
	/** Status information from PSS 1 */
	struct dsl_pmi_pss_info_s pss1_info;
};

/** Get/set a MDI register (Management and Debug Interface) */
struct dsl_pmi_ioctl_dev_reg_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** selects the device register block */
	enum dsl_pmi_device_reg_type_e e_reg_type;
	/** MEI IF register index */
	unsigned int reg_idx;
	/** MEI IF register value */
	unsigned int reg_value;
};

/** MEI debug: destination code for memory (Load/Store unit) access */
#define DSL_PMI_IOCTL_DEBUG_MEM		0x0
/** MEI debug: destination code for CORE register access */
#define DSL_PMI_IOCTL_DEBUG_CORE	0x1
/** MEI debug: destination code for Auxilary register access */
#define DSL_PMI_IOCTL_DEBUG_AUX		0x2

/** Read/write access via MDI debug */
struct dsl_pmi_ioctl_dev_mdi_dbg_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** Debug address/index within the device */
	unsigned int dbg_addr;
	/** Debug PSS selection (0: IPTC, 1: PMD) */
	unsigned int pss_sel;
	/** Address space within the device (CORE, AUX, MEM) */
	unsigned int dbg_dest;
	/** Number of data units to read/write (32-bit) */
	unsigned int datasize_32;
	/** Points to the RD/WR user buffer or used for return if count = 1 */
	unsigned int *pdata_32;
};

/** Read/write access to the device memory (via PCI) */
struct dsl_pmi_ioctl_dev_mem_access_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** memory destination/source address within the device */
	unsigned int mem_addr;
	/** Number of data units to read/write (32-bit) */
	unsigned int datasize_32;
	/** Points to the RD/WR user buffer */
	unsigned int *pdata_32;
};

/** Read the actual thermal zone temperature
*/
struct dsl_pmi_ioctl_dev_thermalzone_temp_s
{
   /** Control struct for data exchange */
   struct dsl_pmi_ioctl_cntrl_s cntrl;

   /** Thermal zone temperature */
   int temperature;
};

/** Reset the devices per device level.
   Therefore, this IOCTL does a reset via the MDI register.

   All ports within the device will be reset.

\remark
   Only already existing devices can be processed.
   Existing devices are cleared from the mask after processing.
*/
struct dsl_pmi_ioctl_dev_reset_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** Gives the reset mode (action) */
	enum dsl_pmi_ioctl_reset_mode_e resetcmd;
	/** Mask individual devices */
	unsigned int dev_mask;
};

/** File info for file upload/download */
struct dsl_pmi_ioctl_file_s
{
   /** Points to the file image */
   unsigned char *pfileimage;
   /** Size of the file image [byte] */
   unsigned int filesize_byte;
};

/** FW Download control: execute all */
#define DSL_PMI_IOCTL_FW_DL_EXEC_ALL	0x0
/** FW DL: skip CRC checks */
#define DSL_PMI_IOCTL_FW_DL_CRC_SKIP	0x1
/** FW DL: skip device reset */
#define DSL_PMI_IOCTL_FW_DL_RST_SKIP	0x2
/** FW DL: skip device start */
#define DSL_PMI_IOCTL_FW_DL_DEV_START_SKIP	0x4
/** FW DL: load the FW image again */
#define DSL_PMI_IOCTL_FW_DL_IMG_REFRESH 0x8
/** FW DL: show image info */
#define DSL_PMI_IOCTL_FW_DL_IMG_SHOW	0x10

/** FW DL: simulation - write IPT and MBox-Descr manual (no/overwrite default pages) */
#define DSL_PMI_IOCTL_FW_DL_SIM_START	0x100

/** FW DL: stop in Boot Init Done state */
#define DSL_PMI_IOCTL_FW_DL_BOOT_INIT_REACH	0x1000

/** FW Download control: collect all flags */
#define DSL_PMI_IOCTL_FW_DL_CNTRL_ALL \
	(  DSL_PMI_IOCTL_FW_DL_CRC_SKIP \
	 | DSL_PMI_IOCTL_FW_DL_RST_SKIP \
	 | DSL_PMI_IOCTL_FW_DL_DEV_START_SKIP \
	 | DSL_PMI_IOCTL_FW_DL_IMG_SHOW \
	 | DSL_PMI_IOCTL_FW_DL_BOOT_INIT_REACH)

/* FW file name - max length */
#define DSL_PMI_FW_FILE_NAME_LEN_MAX   64

/** DSL PMI firmware download */
struct dsl_pmi_ioctl_dev_fw_download_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Mask to select devices */
	unsigned int dev_mask;
	/** Image and download control flags */
	unsigned int dl_cntrl;
	/** DSL PMI firmware image file structure */
	struct dsl_pmi_ioctl_file_s fw_file;
   /** Firmware file name */
   char fw_file_name[DSL_PMI_FW_FILE_NAME_LEN_MAX];
};

/** DSL PMI firmware flash update */
struct dsl_pmi_ioctl_dev_fw_flash_update_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Mask to select devices */
	unsigned int dev_mask;
	/** Image and download control flags */
	unsigned int dl_cntrl;
	/** DSL PMI firmware image file structure */
	struct dsl_pmi_ioctl_file_s fw_file;
	/** DSL firmware image flash file structure */
	struct dsl_pmi_ioctl_file_s fw_flash_file;
};

/** DSL PMI firmware debug buffer */
struct dsl_pmi_ioctl_dev_fw_dbg_buf_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Buffer size in bytes */
	unsigned int buffer_size;
	/** Set buffer availability */
	unsigned int buffer_enabled;
};

/** Autonomous Msg: enable event msg */
#define DSL_PMI_IOCTL_AUTO_CNTRL_EVT	0x00000001
/** Autonomous Msg: enable misc msg */
#define DSL_PMI_IOCTL_AUTO_CNTRL_MISC	0x00000002

/** Autonomous Msg: collects all event types */
#define DSL_PMI_IOCTL_AUTO_CNTRL_DEV_ALL \
	(  DSL_PMI_IOCTL_AUTO_CNTRL_EVT \
	 | DSL_PMI_IOCTL_AUTO_CNTRL_MISC)

/** Autonomous Msg: enable driver msg */
#define DSL_PMI_IOCTL_AUTO_CNTRL_DRV	0x00000001

/** Autonomous Msg: collects all driver types */
#define DSL_PMI_IOCTL_AUTO_CNTRL_DRV_ALL \
	DSL_PMI_IOCTL_AUTO_CNTRL_DRV


/** Autonomous Msg: collects all types */
#define DSL_PMI_IOCTL_AUTO_CNTRL_ALL \
	(  DSL_PMI_IOCTL_AUTO_CNTRL_DEV_ALL \
	 | DSL_PMI_IOCTL_AUTO_CNTRL_DRV_ALL)

/**
   Set up autonomous message handling
*/
struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** number of internal event buffers (buffer size = x * sizeof(device message)) */
	unsigned int n_evt_buffers;
	/** Autonomous device message control mask */
	unsigned int devicemsg_mask;
	/** Autonomous driver message control mask */
	unsigned int drivermsg_mask;
};

/**
   DSL PMI driver and interface statistic data
*/
struct dsl_pmi_ioctl_dev_statistic_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Device number */
	unsigned int dev_num;

	/** FW defined interrupt 0 */
	unsigned int int_msi0;
	/** FW defined interrupt 1 */
	unsigned int int_msi1;
	/** ICB interrupt */
	unsigned int int_msg0;
	/** unknown / unassigned interrupt (not handled by the PMI driver)  */
	unsigned int int_misc;

	/** Receive msg count */
	unsigned int recvmsg;
	/** Receive msg error count */
	unsigned int recvmsgerr;
	/** Receive msg discard count */
	unsigned int recvmsgdiscard;

	/** Receive ACK count */
	unsigned int recvack;
	/** Received ACK discard count */
	unsigned int recvackdiscard;
	/** Receive NFC count */
	unsigned int recvnfc;
	/** Discard NFC count - no waiting user */
	unsigned int recvnfcdiscard;
	/** distribute NFC count */
	unsigned int recvnfcdist;
	/** Discard NFC count - during distribution (per instance) */
	unsigned int recvnfcdistdiscard;
	/** Receive NFC - Event TAN mismatch */
	unsigned int recvnfctanmismatch;

	/** Send msg count */
	unsigned int sendmsg;
	/** Send msg error count */
	unsigned int sendmsgerr;
	/** Inserted events */
	unsigned int insextevt;

	/** Control: firmware load count */
	unsigned int fwload;
	/** Control: firmware load error count */
	unsigned int fwloaderr;
	/** Control: firmware download count */
	unsigned int fwdl;
	/** Control: firmware download error count */
	unsigned int fwdlerr;

	/** Control: drv reset count */
	unsigned int drvswrst;
	/** Control: mdi hardware reset count */
	unsigned int mdihwrst;
};

/**
   DSL PMI driver instance event data
*/
struct dsl_pmi_ioctl_inst_evt_data_s
{
	/** current instance number of the this event control */
	int inst_num;
	/** number of event buffers */
	unsigned int n_evt_buffers;
	/** event control */
	unsigned int evt_ctrl;
	/** FIFO counter */
	unsigned int fifo_count;
};


/**
   DSL PMI driver device event status
*/
struct dsl_pmi_ioctl_dev_evt_status_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Device number */
	unsigned int dev_num;
	/** number of active event user */
	unsigned int n_evt_user;

	/** number of instance event data */
	unsigned int n_inst_evt_data;
	/** user event data */
	struct dsl_pmi_ioctl_inst_evt_data_s *p_inst_evt_data;
};

/**
   Power down the devices per device level.
   Therefore, this IOCTL does a power down via the Line Driver
   Interface (GPIO).

   GPIO14 (LD_TXRX) will be powered down.
*/
struct dsl_pmi_ioctl_dev_power_down_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** Power Down level */
	unsigned int pd_ctrl;
	/** Mask individual devices */
	unsigned int dev_mask;
};

/**
   Status information of an open instance
*/
struct dsl_pmi_ioctl_inst_data_s
{
	/** current instance number */
	int inst_num;
	/** IOCTL last */
	unsigned int ioctl_last;
	/** current user count */
	unsigned int use_cnt;
	/** task pid */
	int task_pid;
	/** task vid */
	int task_vid;
	/** task name */
	char task_name[32];

	/** instance cmd buffer */
	unsigned short inst_cmd_buf[6];
	/** instance ack buffer */
	unsigned short inst_ack_buf[6];
	/** instance event data */
	struct dsl_pmi_ioctl_inst_evt_data_s inst_evt_data;
};

/**
   DSL PMI driver device event status
*/
struct dsl_pmi_ioctl_dev_inst_status_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Device number */
	unsigned int dev_num;
	/** Own instance number */
	unsigned int own_inst;
	/** Number of active open user instances */
	unsigned int n_open;

	/** Return: number of instance event data */
	unsigned int n_inst_data;
	/** Return: instance data */
	struct dsl_pmi_ioctl_inst_data_s *p_inst_data;
};

/** Marks the message payload as byte stream
   - set the flag in the offset field to signal that the msg payload has to be
     handled as a byte stream (no endianess swap). */
#define DSL_PMI_IOCTL_MSG_SEND_OFFSET_PAYL_U8	0x4000

/**
   DSL PMI mailbox message write/read (message catalog)
*/
struct dsl_pmi_ioctl_dev_message_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** Msg ID concerning the message catalog */
	unsigned short msgid;
	/** Reserved for internal use */
	unsigned short control;
	/** Message offset field */
	unsigned short offset;
	/** Size of the payload (byte) */
	unsigned short paylsize_byte;
	/** Message response return code */
	unsigned short ret_code;
	/** size of the payload buffer (>= paylsize_byte) */
	unsigned short paylbufsize_byte;
	/** Points to the message payload */
	unsigned short *ppayload;
};

/**
   DSL PMI device send message
*/
struct dsl_pmi_ioctl_dev_message_send_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Message to write to the mailbox */
	struct dsl_pmi_ioctl_dev_message_s wrmsg;
	/** Message to read from the mailbox (normally expect ack) */
	struct dsl_pmi_ioctl_dev_message_s ackmsg;
};


/*
   Test Mode - Range and Built-In Test Cases

   For testing, the DMA or MEI Debug access can be used.
   Both access types support the autoinc feature.

   Range tests: Access test over the given range with the selected access type.
   - simple WR/RD mode: block-wise WR/RD access
   - WR/RD toggle mode: block-wise WR/RD access, toggle between PCIe and DBG access
   - single WR/RD mode: single write/read access

   Access Types:
   There 2 access types supperted:
   - PCIe access
   - MEI Dbg access (PSS only)

   Pattern Handling:
   Use the pattern for initialization or do an auto-increment

   Error Handling:
   No break in case of access errors (MEI Dbg) or in case of value errors
   (this can be used if a FW mem-test is running in parallel)
*/

/** Range test mode: select simple WR/RD mode
    - block write --> block read check */
#define DSL_PMI_IOCTL_TMODE_RANGE_WR_RD		0x00000001
/** Range test mode: select WR/RD toggle mode
    - block write --> block read check (toggle PCIe/MEI Dbg access mode) */
#define DSL_PMI_IOCTL_TMODE_RANGE_WR_RD_TOGGLE	0x00000002
/** Range test mode: select single WR/RD mode
    - single write --> single read check */
#define DSL_PMI_IOCTL_TMODE_RANGE_SINGLE	0x00000004
/** Range test mode: collects all test modes */
#define DSL_PMI_IOCTL_TMODE_RANGE \
	(DSL_PMI_IOCTL_TMODE_RANGE_WR_RD |\
	 DSL_PMI_IOCTL_TMODE_RANGE_WR_RD_TOGGLE |\
	 DSL_PMI_IOCTL_TMODE_RANGE_SINGLE)

/** Built-in test: Range test over the built-in mem blocks within a given range */
#define DSL_PMI_IOCTL_TMODE_BUILTIN_RANGE	0x00000100
/** Builti-n test: mem border test for all selected built-in mem blocks */
#define DSL_PMI_IOCTL_TMODE_BUILTIN_BORDER	0x00000200
/** Built-in test: MEM page test forr all selected built-in mem blocks */
#define DSL_PMI_IOCTL_TMODE_BUILTIN_MPAGE	0x00000400
/** Built-in test: Range test over all selected built-in mem blocks (block step) */
#define DSL_PMI_IOCTL_TMODE_BUILTIN_BOCK_RANGE	0x00000800
/** Built-in test: collects all built-in range tests */
#define DSL_PMI_IOCTL_TMODE_BUILTIN \
	(DSL_PMI_IOCTL_TMODE_BUILTIN_RANGE |\
	 DSL_PMI_IOCTL_TMODE_BUILTIN_BORDER |\
	 DSL_PMI_IOCTL_TMODE_BUILTIN_MPAGE |\
	 DSL_PMI_IOCTL_TMODE_BUILTIN_BOCK_RANGE)


/** Built-in test control: access type PCIe Access */
#define DSL_PMI_IOCTL_TCNTRL_ACC_PCI  1
/** Built-in test control: access type MEI Debug Access */
#define DSL_PMI_IOCTL_TCNTRL_ACC_DBG  2

/** Built-in test control: do not terminate in case of an error (MEI Debug Err) */
#define DSL_PMI_IOCTL_TCNTRL_NO_BREAK  0x2
/** Built-in test control: do not terminate in case of a wrong value error */
#define DSL_PMI_IOCTL_TCNTRL_NO_BREAK_ON_VALUE_ERR  0x4


/** Built-in test control: use given pattern to init the range */
#define DSL_PMI_IOCTL_TCNTRL_PATTERN_INIT  1
/** Built-in test control: use given pattern and auto increment */
#define DSL_PMI_IOCTL_TCNTRL_PATTERN_INC   2

/** Built-in test control: default pattern for memory tests */
#define DSL_PMI_IOCTL_TCNTRL_PATTERN_DEF 0xA5A5A5A5


/**
   Internal driver tests
*/
struct dsl_pmi_ioctl_dev_test_control_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** Test Mode:
	    Bit[0]: select simple WR/RD mode (\ref DSL_PMI_IOCTL_TMODE_RANGE_WR_RD)
	    Bit[1]: select WR/RD toggle mode (\ref DSL_PMI_IOCTL_TMODE_RANGE_WR_RD_TOGGLE)
	    Bit[2]: select single WR/RD mode (\ref DSL_PMI_IOCTL_TMODE_RANGE_SINGLE)
	    Bit[8]: RANGE built-in test: access  over the selected memory banks;
	*/
	unsigned int tmode;

	/** Test control: 0x000P0DRW
	    Bit[ 0.. 3]: selects write access
	    Bit[ 4.. 7]: selects read access
	    Bit[ 8..11]: error control (no break on access error, value error)
	    Bit[16..19]: pattern handling (init pattern, auto-inc pattern)
	*/
	unsigned int tcontrol;

	/** Destination address used for the test */
	unsigned int taddr;
	/** Memory size to test */
	unsigned int tsize_byte;
	/** Test pattern */
	unsigned int tpattern;
	/** Test loops to be performed */
	unsigned int tloops;
	/** Built-in memory selection */
	unsigned int tselmask;
};


/* === Debug Streams ====================
*/
/** Debug Stream - max data size
   VRX681 Mailbox Buffer Format:
   - VRX618 mailbox buffer = 512
   - Mailbox Format: swap_ctrl=4, msg_ctrl=4
     ==> max message size: 512 - 4 - 4 = 504

   - VRX618 MsgHdr = 8
     ==> max message payload: 496

   - Dbg Stream Data Hdr: stream_id=2, stream_status=2, tx_sym_cnt=4, crc=2, pad=2
     ==> max debug stream payload: 496 - 12 = 484
*/

/** VRX618 Message: max message size */
#define DSL_PMI_IOCTL_MAX_MSG_SIZE		504
/** VRX618 Message: message header size */
#define DSL_PMI_IOCTL_MAX_MSG_HDR_SIZE		8
/** VRX618 Message: max message payload size */
#define DSL_PMI_IOCTL_MAX_MSG_PAYL_SIZE		496

/** VRX618 Debug Stream: data header */
#define DSL_PMI_IOCTL_DBST_MSG_HDR_SIZE		12
/** VRX618 Debug Stream: max data payload */
#define DSL_PMI_IOCTL_MAX_DBST_MSG_PAYL_SIZE	484
/** VRX618 Debug Stream: max data */
#define DSL_PMI_IOCTL_MAX_DBST_MSG_SIZE \
	(DSL_PMI_IOCTL_DBST_MSG_HDR_SIZE + DSL_PMI_IOCTL_MAX_DBST_MSG_PAYL_SIZE)

/** Debug Stream - Error Indication MsgId
   If an overflow occures in FIFO mode an error indication is send with this msg id. */
#define VRX618_CMD_DBG_DEBUG_STREAM_OVL_ERR	0xFFF0

/** Debug Stream Release - keep statistics */
#define DSL_PMI_DBST_RELEASE_CTRL_KEEP_STAT	0x00000001
/** Debug Stream Reset - keep statistics */
#define DSL_PMI_DBST_RESET_CTRL_KEEP_STAT	DSL_PMI_DBST_RELEASE_CTRL_KEEP_STAT
/** Debug Stream Set Config - enable with setup */
#define DSL_PMI_DBST_SET_CFG_CTRL_ENABLE	0x00000001

/** Debug Stream Start / Stop control - enable/disable driver dbg streams */
#define DSL_PMI_DBST_START_STOP_CTRL_EN_DIS_DRV	0x00000001
/** Debug Stream Start / Stop control - enable/disable FW dbg streams */
#define DSL_PMI_DBST_START_STOP_CTRL_EN_DIS_FW	0x00000002
/** Debug Stream Start / Stop control - update FW config */
#define DSL_PMI_DBST_START_STOP_CTRL_UPD_FW_CFG	0x00000004

/** Operation mode of the debug stream handling
*/
enum pmi_dbg_stream_op_mode_e
{
	/** default/cfg mode, default is ring mode, used if the mode is still not set */
	e_dbst_op_mode_default = 0,
	/** fill mode, write incoming data until the buffer is full */
	e_dbst_op_mode_fill = 1,
	/** ring mode, write incoming data and wrap around at the end */
	e_dbst_op_mode_ring = 2,
	/** FIFO mode, write incoming data until the buffer is full, add an error
	   indication if an overflow occures */
	e_dbst_op_mode_fifo = 3
};
/** Debug Streams - first operation mode */
#define DSL_PMI_DBST_OP_MODE_FIRST	e_dbst_op_mode_default
/** Debug Streams - last operation mode */
#define DSL_PMI_DBST_OP_MODE_LAST	e_dbst_op_mode_fifo

/**
   Release the Debug Stream Configuration
*/
struct dsl_pmi_ioctl_dbst_cfg_release_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Debug streams release control
	    - 0x00 release all
	    - 0x01 keep statistics */
	unsigned int rel_ctrl;
};

/**
   Reset the Debug Stream setup
*/
struct dsl_pmi_ioctl_dbst_dev_reset_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Debug streams reset control
	    - 0x01 keep statistics */
	unsigned int rst_ctrl;
};


/**
   Set/Get Debug Stream configuration.
*/
struct dsl_pmi_ioctl_dbst_dev_config_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** setup control
	    0x01: enable with setup */
	unsigned int set_ctrl;
	/** Debug streams operation mode */
	enum pmi_dbg_stream_op_mode_e e_dbst_op_mode;
	/** buffer size (byte) of the debug stream data FIFO */
	unsigned int fifo_buf_size;
	/** Get: returns the current used size of the debug stream data FIFO */
	unsigned int fifo_use_size;
};

/**
   Set up autonomous message handling
*/
struct dsl_pmi_ioctl_dbst_start_stop_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** start control
	    0x01: enable/disable device debug streams
	    0x02: start/stop FW debug streams
	    0x04: update FW config */
	unsigned int start_stop_ctrl;
};

/**
   DSL PMI driver - Debug Streams FW configuration
   (used for update the FW debug stream config)
*/
struct dsl_pmi_ioctl_dbst_fw_config_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Debug streams FW config masks */
	unsigned int dbg_stream_cfg[5];
};

/**
   DSL PMI driver - Debug Streams data get
   If data are available, the maximum possible messages are copied to the given
   user buffer until:
   - max_msg_read reached
   - timeout reached
   - user buffer is full
*/
struct dsl_pmi_ioctl_dbst_user_data_get_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;

	/** max number of debug stream messages to read with this call
	    If 0: no limit, read the available messages. */
	unsigned int max_msg_read;
	/** wait time until return
	    0: no waittime, read the available messages and return */
	unsigned int timeout_ms;
	/** buffer size (byte) [IN] and number of read bytes [OUT] */
	unsigned int buf_size;
	/** points to the Debug Stream user buffer */
	unsigned char *p_data_buf;
};


/**
   DSL PMI driver - Debug Streams statistic data
*/
struct dsl_pmi_dbst_dev_statistic_s
{
	/** total number of received (host to device) messages */
	unsigned int dbst_d2h_msg_total;
	/** total size of received (host to device) message data */
	unsigned int dbst_d2h_msg_total_size;
	/** processed number of received (host to device) messages */
	unsigned int dbst_d2h_msg_proc;
	/** processed size of received (host to device) message data */
	unsigned int dbst_d2h_msg_proc_size;

	/** number of stored messages to the FIFO buffer */
	unsigned int dbst_h2b_msg;
	/** size of stored message data to the FIFO buffer */
	unsigned int dbst_h2b_msg_size;
	/** number of read messages from the FIFO buffer (by the user) */
	unsigned int dbst_b2u_msg;
	/** size of read message data from the FIFO buffer (by the user) */
	unsigned int dbst_b2u_msg_size;

	/** discarded number of received messages - missing init */
	unsigned int dbst_d2h_msg_disc_noinit;
	/** discarded size of received message data - missing init */
	unsigned int dbst_d2h_msg_disc_noinit_size;
	/** discarded number of received messages - disabled */
	unsigned int dbst_d2h_msg_disc_disable;
	/** discarded size of received message data - disabled */
	unsigned int dbst_d2h_msg_disc_disable_size;

	/** discarded number of received messages - read error (RING) */
	unsigned int dbst_d2h_msg_disc_rd_err;
	/** discarded size of received message data - read error (RING) */
	unsigned int dbst_d2h_msg_disc_rd_err_size;

	/** discarded number of received messages - read conflict (RING) */
	unsigned int dbst_d2h_msg_disc_rd_conflict;
	/** discarded size of received message data - read conflict (RING) */
	unsigned int dbst_d2h_msg_disc_rd_conflict_size;

	/** discarded number of received messages - fifo full */
	unsigned int dbst_d2h_msg_disc_fifo_full;
	/** discarded size of received message data - fifo full */
	unsigned int dbst_d2h_msg_disc_fifo_full_size;

	/** number of overwritten messages in the FIFO buffer (RING) */
	unsigned int dbst_h2b_msg_ring_over_wr;
	/** size of overwritten message data in the FIFO buffer (RING) */
	unsigned int dbst_h2b_msg_ring_over_size;

	/** number of corrupted messages */
	unsigned int dbst_corrupt_msg;
	/** number of reported device overflows */
	unsigned int dbst_dev_overflow;
	/** number of detected TAN errors */
	unsigned int dbst_tan_lost;
	/** number of FIFO buffer overflows */
	unsigned int dbst_fifo_buf_ovfl;
	/** number of FIFO buffer overflow indication */
	unsigned int dbst_fifo_buf_ovfl_send;

	/** start time of the debug stream handling */
	unsigned int  dbst_start_time;
	/** current time */
	unsigned int  dbst_curr_time;
};

/**
DSL PMI driver - Debug Streams statistic data
*/
struct dsl_pmi_ioctl_dbst_dev_statistic_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Device number */
	unsigned int dev_num;
	/** Debug Stream statistics */
	struct dsl_pmi_dbst_dev_statistic_s dbst_stat;
};

/* === Event Insert ====================
*/
/* Event Insert - max data size
VRX681 Mailbox Buffer Format:
- VRX618 mailbox buffer = 512
- Mailbox Format: swap_ctrl=4, msg_ctrl=4
==> max message size: 512 - 4 - 4 = 504

- VRX618 MsgHdr = 8
==> max message payload: 496
*/

/** Create operation flag */
#define	DSL_PMI_EVT_INS_OP_CREATE	0
/** Start operation flag */
#define DSL_PMI_EVT_INS_OP_START	1
/** Stop operation flag */
#define DSL_PMI_EVT_INS_OP_STOP		2
/** Pause operation flag */
#define DSL_PMI_EVT_INS_OP_PAUSE	3
/** Resume operation flag */
#define DSL_PMI_EVT_INS_OP_RESUME	4
/** Release operation flag */
#define DSL_PMI_EVT_INS_OP_RELEASE	5

/** Event Insert Magic Number */
#define DSL_PMI_MAGIC_NB_EVT_INS 0xFEEDBEEF

/** Event Insert Header
    Header of buffer structure to be transfered to driver */
struct dsl_drv_pmi_evt_ins_hdr_s
{
	/** Magic Number */
	unsigned int magic;
	/** Number of messages within the buffer*/
	unsigned int n_msgs;
	/** Total buffer size */
	unsigned int buffer_size;
};

/** Event Insert Table Header
    Contains information about each message contained in the buffer */
struct dsl_drv_pmi_evt_ins_table_hdr_s
{
	/** Device number */
	unsigned int dev_num;
	/** Timestamp */
	unsigned int timestamp;
	/** Offset within the buffer */
	unsigned int offset;
};

/**
DSL PMI driver - Event Insert create device
*/
struct dsl_pmi_ioctl_evt_ins_create_s {

	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Loopcount setting
	    1: loop disabled
	    n: loop n times */
	unsigned int loopcnt;
	/** Timestamp setting
	    0: use default time interval (x ms)
	    1: try to get timestamp from input (requires specific format)
	    n: use n as default time interval (ms) */
	unsigned int timestamp;
	/** Process setting (page request events won't be processed)
	    0: distribute only
	    1: process event if possible */
	unsigned int process;
	/** Event Insert buffer size (bytes) */
	unsigned int buf_size;
	/** Points to buffer data */
	struct dsl_drv_pmi_evt_ins_hdr_s *p_evt_ins_hdr;
};

/** Event insert start/stop
*/
struct dsl_pmi_ioctl_evt_ins_start_stop_s {

	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
};

/** Event insert halt/refuse
*/
struct dsl_pmi_ioctl_evt_ins_pause_resume_s{

	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
};

/** Event insert release device
*/
struct dsl_pmi_ioctl_evt_ins_release_s {

	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
};


/* --------------------------------------------------------------------------
   EOC Transparent Forwarding (EOC TFW) - Datagram Receive

   To support the Annex-S standard a data transfer via the EOC channel is required.
   The datagrams are coming in via EOC but filtered out by the VRX618 FW.
   The VRX618 FW forwards the datagrams via corresponding event messages to the host.
   The further processing of the data is done by a upper layer. Therefore the data
   are transparent forwarded.

   The data are transfered blockwise in several section. Because the section size
   is bigger than the max FW payload size, one section might be splitted into
   several FW messages.
   All sections (window size) have to be collected to a so called window and this
   window have to be acknowledged after the window is complete.

   The PMI driver filters out the corresponding event messages from the FW and
   collects the data within an internal buffer. The max size of the section and
   the number of sections (window size) defines the size of the internal buffer.
   The user has to read out the received window.

Note:
   The corresponding protocol (acknowledge, etc) is handled by the upper layer SW.
   The upper layer SW has to wait and read out a window and has to send the corresponding ACK.

*/

/** VRX618 EOC TFW - Payload Filter Mode
*/
enum dsl_pmi_tfw_payl_filter_mode_e
{
	/** TFW feature is switched off, discards all incoming TFW events */
	e_tfw_payl_filter_mode_none = 0,
	/** Collect the FW message payload (FW TFW hdr + EOC message) */
	e_tfw_payl_filter_mode_fw_eoc_msg = 1,
	/** Collect the FW message payload (FW TFW hdr + EOC message)
	    and support the read out per datagram */
	e_tfw_payl_filter_mode_eoc_msg = 2,
	/** Collect the whole VRX618 FW message (msg header + payload)
	    (for debugging) */
	e_tfw_payl_filter_mode_fw_msg = 3
};
/** VRX618 EOC TFW - first filter mode */
#define DSL_PMI_TFW_FILTER_MODE_FIRST	e_tfw_payl_filter_mode_none
/** VRX618 EOC TFW - last filter mode */
#define DSL_PMI_TFW_FILTER_MODE_LAST	e_tfw_payl_filter_mode_fw_msg

/** VRX618 EOC TFW - driver data transfer while the TFW handling */
enum dsl_pmi_tfw_drv_data_trans_e
{
	/** TFW handling - driver data transfer disabled */
	e_tfw_drv_data_trans_disable = 0,
	/** TFW handling - driver data transfer enabled */
	e_tfw_drv_data_trans_enable = 1
};

/**
   Release the TFW Configuration
*/
struct dsl_pmi_ioctl_tfw_dev_cfg_release_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
};

/** VRX618 EOC TFW - reset window buffer */
#define DSL_PMI_IOCTL_TFW_RESET_WIN_BUF	0x00000001
/** VRX618 EOC TFW - reset statistics */
#define DSL_PMI_IOCTL_TFW_RESET_STAT	0x00000002

/**
   Reset the TFW setup
*/
struct dsl_pmi_ioctl_tfw_reset_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** reset control
	    - \ref DSL_PMI_IOCTL_TFW_RESET_WIN_BUF: reset window buffer
	    - \ref DSL_PMI_IOCTL_TFW_RESET_STAT: reset the statistics */
	unsigned int rst_ctrl;
};

/**
   Set/Get TFW configuration.
*/
struct dsl_pmi_ioctl_tfw_dev_config_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** TFW payload filter mode */
	enum dsl_pmi_tfw_payl_filter_mode_e e_tfw_payl_filter_mode;
	/** enable/disable driver data transfer */
	enum dsl_pmi_tfw_drv_data_trans_e e_drv_data_trans;
	/** window size - number of sections per window */
	unsigned int window_size;
	/** Get: returns the current used size for one datagram section */
	unsigned int tfw_sec_buf_size;
	/** Get: returns the current used size of the driver TFW window buffer
	   (user window size + internal addon) */
	unsigned int tfw_buffer_size;
};

/**
   Returns the TFW status.
*/
struct dsl_pmi_ioctl_tfw_status_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** driver data transfer mode enabled/disabled */
	enum dsl_pmi_tfw_drv_data_trans_e e_drv_data_trans;
	/** Window size - number of sections per window */
	unsigned int window_size;
	/** Returns the used internal size of one datagram section */
	unsigned int tfw_sec_buf_size;
	/** Returns the used internal size of the TFW window buffer */
	unsigned int tfw_buffer_size;

	/** Current written data to the buffer - pending, wait for flush indication */
	unsigned int tfw_wr_data_size;
	/** Current available data ready for read by the user */
	unsigned int tfw_flush_data_size;
	/** Current total number of data - current buffer fill level */
	unsigned int tfw_total_data_size;
};


/**
   Setup / change the driver while data transfer
   - activ: reduce the PMI driver polling cycle and sleep time
   - inactiv: restore the PMI driver polling cycle and sleep time
*/
struct dsl_pmi_ioctl_tfw_drv_data_trans_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** enable/disable driver data transfer */
	enum dsl_pmi_tfw_drv_data_trans_e e_drv_data_trans;
};


/** VRX618 EOC TFW Data Get[IN] - return datagrams */
#define DSL_PMI_IOCTL_TFW_DATA_IN_DATAGRAM	0x00000000
/** VRX618 EOC TFW Data Get[IN] - return datagrams */
#define DSL_PMI_IOCTL_TFW_DATA_IN_DATAGRAM_SINGLE	0x00000001
/** VRX618 EOC TFW Data Get[IN] - return available data */
#define DSL_PMI_IOCTL_TFW_DATA_IN_AVAIL	0x00000002
/** VRX618 EOC TFW Data Get[IN] - collect all IN flags */
#define DSL_PMI_IOCTL_TFW_DATA_IN_MASK \
	( DSL_PMI_IOCTL_TFW_DATA_IN_DATAGRAM \
	| DSL_PMI_IOCTL_TFW_DATA_IN_DATAGRAM_SINGLE \
	| DSL_PMI_IOCTL_TFW_DATA_IN_AVAIL)

/** VRX618 EOC TFW Data Get[OUT] - window complete */
#define DSL_PMI_IOCTL_TFW_DATA_OUT_COMPLETE	0x00000000
/** VRX618 EOC TFW Data Get[OUT] - window in-complete,
    valid for transparent read mode */
#define DSL_PMI_IOCTL_TFW_DATA_OUT_INCOMPLETE	0x00000001
/** VRX618 EOC TFW Data Get[OUT] - input timeout,
    receice aborted because of timeout on the remote side (protocol).
    No further incoming data */
#define DSL_PMI_IOCTL_TFW_DATA_OUT_PROT_TOUT	0x00000002

/** VRX618 EOC TFW Data Get[OUT] - user reset,
    The TFW operation has been terminated by the user (reset of the TFW) */
#define DSL_PMI_IOCTL_TFW_DATA_OUT_USR_RST	0x00010000
/** VRX618 EOC TFW Data Get[OUT] - user timeout,
    the given user timeout was elapsed */
#define DSL_PMI_IOCTL_TFW_DATA_OUT_USR_TOUT	0x00020000

/** VRX618 EOC TFW Data Get[OUT] - collect all OUT flags */
#define DSL_PMI_IOCTL_TFW_DATA_OUT_MASK \
	( DSL_PMI_IOCTL_TFW_DATA_OUT_COMPLETE \
	| DSL_PMI_IOCTL_TFW_DATA_OUT_INCOMPLETE \
	| DSL_PMI_IOCTL_TFW_DATA_OUT_PROT_TOUT \
	| DSL_PMI_IOCTL_TFW_DATA_OUT_USR_RST \
	| DSL_PMI_IOCTL_TFW_DATA_OUT_USR_TOUT)



/**
   DSL PMI driver - TFW window data get
   If data are available, the data are copied to the given user buffer.
   The number of returned bytes and the status / error is returned.
*/
struct dsl_pmi_ioctl_tfw_user_data_get_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** controls the get operation and returns the result of the operation
	   [IN] controls the get operation
	   \ref DSL_PMI_IOCTL_TFW_DATA_IN_DATAGRAM
	   \ref DSL_PMI_IOCTL_TFW_DATA_IN_DATAGRAM_SINGLE
	   \ref DSL_PMI_IOCTL_TFW_DATA_IN_AVAIL
	   [OUT] returns the result of the operation
	   \ref DSL_PMI_IOCTL_TFW_DATA_OUT_COMPLETE
	   \ref DSL_PMI_IOCTL_TFW_DATA_OUT_INCOMPLETE
	   \ref DSL_PMI_IOCTL_TFW_DATA_OUT_PROT_TOUT
	   \ref DSL_PMI_IOCTL_TFW_DATA_OUT_USR_RST
	   \ref DSL_PMI_IOCTL_TFW_DATA_OUT_USR_TOUT */
	unsigned int get_cntrl;
	/** wait time until return
	    0: no waittime, read a compelte window or available messages and return */
	unsigned int timeout_ms;
	/** buffer size (byte) [IN] and number of read bytes [OUT] */
	unsigned int buf_size;
	/** points to the user buffer */
	unsigned char *p_data_buf;
};


/**
   DSL PMI driver - TFW statistics
*/
struct dsl_pmi_tfw_statistic_s
{
	/** TFW Evt Message received: total number of received messages */
	unsigned int tfw_d2h_msg_total;
	/** TFW Evt Message received: payload size of received messages */
	unsigned int tfw_d2h_msg_total_size;

	/** TFW Evt Message received: total number of discarded TFW messages */
	unsigned int tfw_d2h_msg_total_disc;
	/** TFW Evt Message received: payload of discarded TFW messages */
	unsigned int tfw_d2h_msg_total_disc_size;

	/** TFW Evt Message process: number of processed messages
	    (copied to the buffer) */
	unsigned int tfw_evt_proc;
	/** TFW Evt Message process: payload [+ ovh] size of processed messages
	    (copied to the buffer) */
	unsigned int tfw_evt_proc_size;

	/** TFW Evt Message process: number of discarded TFW events */
	unsigned int tfw_evt_proc_disc;
	/** TFW Evt Message process: data size of discarded TFW events */
	unsigned int tfw_evt_proc_disc_size;

	/** TFW User Data Get: number of ioctl calls (returning data buffer to user) */
	unsigned int tfw_evt_b2u;
	/** TFW User Data Get: size of data copied from the buffer to the user */
	unsigned int tfw_evt_b2u_size;

	/** TFW Evt Message process: number of detected section start indication */
	unsigned int tfw_n_sect_ind_start;
	/** TFW Evt Message process: number of detected section stop indication */
	unsigned int tfw_n_sect_ind_stop;
	/** TFW Evt Message process: number of detected section flush indication */
	unsigned int tfw_n_sect_ind_flush;

	/** start time of the TFW window (start flag) */
	unsigned int  tfw_win_start_time;
	/** end time of the TFW window (end/flush flag) */
	unsigned int  tfw_win_end_time;
};

/**
   DSL PMI driver - TFW statistics data
*/
struct dsl_pmi_ioctl_tfw_statistic_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** Device number */
	unsigned int dev_num;
	/** Debug Stream statistics */
	struct dsl_pmi_tfw_statistic_s tfw_stat;
};


/* --------------------------------------------------------------------------
   Operation related ioctl commands (Datapath driver access)
*/

/** PMI - Datapath interface: DP config state - INIT */
#define PMI_DP_ACC_DEV_CFG_STATE_INIT		0
/** PMI - Datapath interface: DP config state - CONST */
#define PMI_DP_ACC_DEV_CFG_STATE_CONST		1
/** PMI - Datapath interface: DP config state - DYNAMIC */
#define PMI_DP_ACC_DEV_CFG_STATE_DYNAMIC	2
/** PMI - Datapath interface: DP config state - WRITE */
#define PMI_DP_ACC_DEV_CFG_STATE_WRITE		3
/** PMI - Datapath interface: DP config state - DEV_START */
#define PMI_DP_ACC_DEV_CFG_STATE_DEV_START	4
/** PMI - Datapath interface: DP config state - DEV_RUN */
#define PMI_DP_ACC_DEV_CFG_STATE_DEV_RUN	5
/** PMI - Datapath interface: DP config state - Dev in fail state */
#define PMI_DP_ACC_DEV_CFG_STATE_FAIL		6

/** PMI - PMI - Datapath interface: DP config state first */
#define PMI_DP_ACC_DEV_CFG_STATE_FIRST		PMI_DP_ACC_DEV_CFG_STATE_INIT
/** PMI - PMI - Datapath interface: DP config state last */
#define PMI_DP_ACC_DEV_CFG_STATE_LAST		PMI_DP_ACC_DEV_CFG_STATE_FAIL
/** PMI - Datapath interface: DP config state names */
#define PMI_DP_ACC_DEV_CFG_STATE_STR \
	{"INIT", "CONST", "DYNAMIC", "WRITE", "DEV_START", "DEV_RUN", "FAIL"}


/** PMI - Datapath interface: DP TC mode - NONE */
#define PMI_DP_ACC_DEV_CFG_TC_MODE_NONE 	0
/** PMI - Datapath interface: DP TC mode - PTM */
#define PMI_DP_ACC_DEV_CFG_TC_MODE_PTM		1
/** PMI - Datapath interface: DP TC mode - PTM Bonding */
#define PMI_DP_ACC_DEV_CFG_TC_MODE_PTM_BND	2
/** PMI - Datapath interface: DP TC mode - ATM */
#define PMI_DP_ACC_DEV_CFG_TC_MODE_ATM		3

/** PMI - Datapath interface: DP TC mode first */
#define PMI_DP_ACC_DEV_CFG_TC_MODE_FIRST	PMI_DP_ACC_DEV_CFG_TC_MODE_NONE
/** PMI - Datapath interface: DP TC mode last */
#define PMI_DP_ACC_DEV_CFG_TC_MODE_LAST		PMI_DP_ACC_DEV_CFG_TC_MODE_ATM
/** PMI - Datapath interface: DP config state names */
#define PMI_DP_ACC_DEV_CFG_TC_MODE_STR \
	{"NONE", "PTM", "PTM_BND", "ATM"}

/** PMI - Datapath interface: DP FCS disable */
#define PMI_DP_ACC_DEV_CFG_FCS_OFF          0
/** PMI - Datapath interface: DP FCS enable */
#define PMI_DP_ACC_DEV_CFG_FCS_ON           1

/**
   Get/set the datapath device config state
*/
struct dsl_pmi_ioctl_dp_dev_cfg_state_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** return / error code of the datapath driver operation */
	int dp_op_nerror;
	/** datapath - PCIe device interface number */
	unsigned int dp_pcie_devif_num;
	/** device config states
	    0 (INIT), 1 (CONST), 2 (DYNAMIC), 3 (WRITE), 4 (DEV_START), 5 (DEV_RUN) */
	unsigned int dp_dev_cfg_state;
	/** device TC mode
	    0 (NONE), 1 (PTM), 2 (PTM_BND), 3 (ATM) */
	unsigned int dp_dev_tc_mode;
};

/**
   Get/set the datapath line showtime configuration
*/
struct dsl_pmi_ioctl_dp_showtime_cfg_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** return / error code of the datapath driver operation */
	int dp_op_nerror;
	/** datapath - PCIe device interface number */
	unsigned int dp_pcie_devif_num;
	/** line showtime state
	    0: no showtime, 1: showtime */
	unsigned int dp_showtime_cfg;
};

/**
   Datapath host descriptor counter
*/
struct dsl_pmi_ioctl_dp_host_desc_cnt_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** return / error code of the datapath driver operation */
	int dp_op_nerror;
	/** returns the PCIe interface */
	unsigned int pcie_devif_num;
	/** datapath -  total TxIn HD's */
	unsigned int txin_hd_cnt;
	/** datapath -  total TxOut HD's */
	unsigned int txout_hd_cnt;
	/** datapath -  total RxIn HD's */
	unsigned int rxin_hd_cnt;
	/** datapath -  total RxOut HD's */
	unsigned int rxout_hd_cnt;
};

/**
   Datapath activation counter
*/
struct dsl_pmi_ioctl_dp_activation_cnt_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** return / error code of the datapath driver operation */
	int dp_op_nerror;
	/** returns the PCIe interface */
	unsigned int pcie_devif_num;
	/** datapath - total acticvations.
	    Its heart beat counter, it keeps incrementing; indicate ACA is active */
	unsigned int total_act_cnt;
	/** datapath - total TxIn acticvations */
	unsigned int txin_act_cnt;
	/** datapath - total TxOut acticvations */
	unsigned int txout_act_cnt;
	/** datapath - total RxIn acticvations */
	unsigned int rxin_act_cnt;
	/** datapath - total RxOut acticvations */
	unsigned int rxout_act_cnt;
};

/** Shutdown the TX traffic */
#define DSL_PMI_DP_TRAFFIC_CTRL_OP_TX_SDOWN	0x00000001
/** Shutdown the RX traffic */
#define DSL_PMI_DP_TRAFFIC_CTRL_OP_RX_SDOWN	0x00000002
/** Return the number of lost buffers */
#define DSL_PMI_DP_TRAFFIC_CTRL_OP_LOST_BUF	0x00000004
/** Stop the ACA FW */
#define DSL_PMI_DP_TRAFFIC_CTRL_OP_ACA_FW_STOP	0x00000010

#define DSL_PMI_DP_TRAFFIC_CTRL_OP_STOP \
	(  DSL_PMI_DP_TRAFFIC_CTRL_OP_TX_SDOWN \
	 | DSL_PMI_DP_TRAFFIC_CTRL_OP_RX_SDOWN \
	 | DSL_PMI_DP_TRAFFIC_CTRL_OP_LOST_BUF)

/**
   Datapath traffic shutdown
*/
struct dsl_pmi_ioctl_dp_traffic_ctrl_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** return / error code of the datapath driver operation */
	int dp_op_nerror;
	/** returns the PCIe interface */
	unsigned int pcie_devif_num;
	/** selects the shutdown operations
	   0x00000001 shutdown TX direction
	   0x00000002 shutdown RX direction
	   0x00000004 get lost buffer
	   0x00000010 stop ACA FW */
	unsigned int op_mask;
	/** timeout [ms] for waiting for outstanding buffers */
	unsigned int timeout_ms;
	/** returns the number of lost TX buffers */
	unsigned int tx_buffer_lost;
	/** returns the number of lost RX buffers */
	unsigned int rx_buffer_lost;
};

/**
   Datapath FCS configuration
*/
struct dsl_pmi_ioctl_dp_fcs_cfg_s
{
    /** Control struct for data exchange */
    struct dsl_pmi_ioctl_cntrl_s cntrl;
    /** return / error code of the datapath driver operation */
    int dp_op_nerror;
    /** returns the PCIe interface */
    unsigned int pcie_devif_num;
    /** fcs mode state
	    0: disable fcs, 1: enable fcs */
    unsigned int dp_dev_fcs_state;
};

/* --------------------------------------------------------------------------
   Operation related ioctl commands (Dynamic Rate Reporting access)
*/

#define DSL_PMI_DRR_OP_CFG_INIT			0x00000001
#define DSL_PMI_DRR_OP_CFG_RELEASE		0x00000002
#define DSL_PMI_DRR_OP_CFG_RECONFIG		0x00000003

#define DSL_PMI_DRR_OP_CTRL_START		0x00000001
#define DSL_PMI_DRR_OP_CTRL_STOP		0x00000002
#define DSL_PMI_DRR_OP_CTRL_PAUSE		0x00000003
#define DSL_PMI_DRR_OP_CTRL_REWOKE		0x00000004

#define DSL_PMI_DRR_IFNAME_LEN_MAX		32
#define DSL_PMI_DRR_NRM_MAX			4

/** DRR Add-on - Configuration */
struct dsl_pmi_ioctl_drr_cfg_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** return / error code of the drr operation */
	int drr_op_nerror;
	/** returns the PCIe interface */
	unsigned int pcie_devif_num;
	/** selects operation mode
	   0x00000001 init
	   0x00000002 release
	   0x00000003 reconfig */
	unsigned int op_mask;
	/** DRR instance number */
	unsigned int id;
	/** queues' interface name */
	char ifname[DSL_PMI_DRR_IFNAME_LEN_MAX];
	/** reporting refresh rate [us] */
	unsigned int period_us;
	/** reporting FW destination memory address */
	unsigned int dest_address;
};

/** DRR Add-on - Control */
struct dsl_pmi_ioctl_drr_ctrl_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** return / error code of the drr operation */
	int drr_op_nerror;
	/** returns the PCIe interface */
	unsigned int pcie_devif_num;
	/** selects operation mode:
	   0x00000001 start
	   0x00000002 stop
	   0x00000003 pause
	   0x00000004 rewoke */
	unsigned int op_mask;
	/** DRR instance number */
	unsigned int id;
};

/** DRR Add-on - Queue Fill Level configuration */
struct dsl_pmi_ioctl_drr_qfl_s
{
	/** Control struct for data exchange */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	/** return / error code of the drr operation */
	int drr_op_nerror;
	/** returns the PCIe interface */
	unsigned int pcie_devif_num;
	/** DRR instance number */
	unsigned int id;
	/** number of queues to be reported - resource metric size */
	unsigned int report_queues_no;
	/** reporting values */
	unsigned int values[DSL_PMI_DRR_NRM_MAX];
};


/**
   Collect all arg structures
*/
union dsl_pmi_ioctl_args_u
{
	/* \/ Tells doxygen to skip this section */
	/** @cond */
	struct dsl_pmi_ioctl_cntrl_s cntrl;
	struct dsl_pmi_ioctl_drv_retcode_s dev_retcode;
	struct dsl_pmi_ioctl_drv_version_s drv_version;
	struct dsl_pmi_ioctl_pcie_if_data_set_s pcie_if_data_set;
	struct dsl_pmi_ioctl_pcie_if_data_get_s pcie_if_data_get;
	struct dsl_pmi_ioctl_drv_config_set_s drv_config_set;
	struct dsl_pmi_ioctl_drv_config_get_s drv_config_get;
	struct dsl_pmi_ioctl_drv_dbg_level_s drv_dbg_level;
	struct dsl_pmi_ioctl_glb_config_s glb_config;
	struct dsl_pmi_ioctl_dev_config_s dev_config;
	struct dsl_pmi_ioctl_dev_control_s dev_control;
	struct dsl_pmi_ioctl_dev_status_s dev_status;
	struct dsl_pmi_ioctl_dev_warmstart_s dev_warmstart;
	struct dsl_pmi_ioctl_icb_config_s icb_config;
	struct dsl_pmi_ioctl_pss_status_s pss_status;
	struct dsl_pmi_ioctl_icb_status_s icb_status;
	struct dsl_pmi_ioctl_dev_reg_s dev_reg;
	struct dsl_pmi_ioctl_dev_mdi_dbg_s dev_mdi_dbg;
	struct dsl_pmi_ioctl_dev_mem_access_s dev_mem_access;
	struct dsl_pmi_ioctl_dev_thermalzone_temp_s dev_thermalzone_temp;
	struct dsl_pmi_ioctl_dev_reset_s dev_reset;
	struct dsl_pmi_ioctl_file_s file;
	struct dsl_pmi_ioctl_dev_fw_download_s dev_fw_download;
	struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s dev_auto_msg_ctrl;
	struct dsl_pmi_ioctl_dev_statistic_s dev_statistic;
	struct dsl_pmi_ioctl_dev_message_send_s dev_message_send;
	struct dsl_pmi_ioctl_dev_message_s dev_message;
	struct dsl_pmi_ioctl_dev_test_control_s drv_test_control;
	struct dsl_pmi_ioctl_dbst_cfg_release_s dbst_cfg_release;
	struct dsl_pmi_ioctl_dbst_dev_reset_s dbst_dev_reset;
	struct dsl_pmi_ioctl_dbst_dev_config_s dbst_dev_config;
	struct dsl_pmi_ioctl_dbst_start_stop_s dbst_start_stop;
	struct dsl_pmi_ioctl_dbst_fw_config_s dbst_fw_config;
	struct dsl_pmi_ioctl_dbst_user_data_get_s dbst_user_data;
	struct dsl_pmi_ioctl_dbst_dev_statistic_s dbst_dev_statistic;
	struct dsl_pmi_ioctl_evt_ins_create_s evt_ins_create;
	struct dsl_pmi_ioctl_evt_ins_start_stop_s evt_ins_start_stop;
	struct dsl_pmi_ioctl_evt_ins_pause_resume_s evt_ins_pause_resume;
	struct dsl_pmi_ioctl_evt_ins_release_s evt_ins_release;
	struct dsl_pmi_ioctl_inst_evt_data_s inst_evt_data;
	struct dsl_pmi_ioctl_dev_evt_status_s dev_evt_status;
	struct dsl_pmi_ioctl_dev_power_down_s dev_power_down;
	struct dsl_pmi_ioctl_inst_data_s inst_data;
	struct dsl_pmi_ioctl_dev_inst_status_s dev_inst_status;
	struct dsl_pmi_ioctl_dp_dev_cfg_state_s dp_dev_cfg_state;
	struct dsl_pmi_ioctl_dp_showtime_cfg_s dp_showtime_cfg;
	struct dsl_pmi_ioctl_dp_host_desc_cnt_s dp_host_desc_cnt;
	struct dsl_pmi_ioctl_dp_activation_cnt_s dp_activation_cnt;
	struct dsl_pmi_ioctl_dp_traffic_ctrl_s dp_traffic_ctrl;
	struct dsl_pmi_ioctl_dp_fcs_cfg_s dp_fcs_cfg;
	struct dsl_pmi_ioctl_drr_cfg_s drr_cfg;
	struct dsl_pmi_ioctl_drr_ctrl_s drr_ctrl;
	struct dsl_pmi_ioctl_drr_qfl_s drr_qfl;
	struct dsl_pmi_ioctl_dev_fw_dbg_buf_s dev_fw_dbg_buf;
	struct dsl_pmi_ioctl_dev_fw_flash_update_s dev_fw_flash;
	struct dsl_pmi_ioctl_tfw_dev_cfg_release_s tfw_dev_cfg_release;
	struct dsl_pmi_ioctl_tfw_dev_config_s tfw_dev_config;
	struct dsl_pmi_ioctl_tfw_status_s tfw_status;
	struct dsl_pmi_ioctl_tfw_reset_s tfw_reset;
	struct dsl_pmi_ioctl_tfw_drv_data_trans_s tfw_drv_data_trans;
	struct dsl_pmi_ioctl_tfw_user_data_get_s tfw_user_data_get;
	struct dsl_pmi_ioctl_tfw_statistic_s tfw_statistic;
	/** @endcond */
};





/* ==========================================================================
   ioctl commands
   ========================================================================== */

/** Ioctl type: access driver, init or config (no HW setup required) */
#define DSL_PMI_IOC_TYPE_DRV  'D'

/** Ioctl type: access HW, device config (base address) required */
#define DSL_PMI_IOC_TYPE_DEV  'H'

/** Ioctl type: operation, device config and FW in operation required */
#define DSL_PMI_IOC_TYPE_OP  'F'

/** Ioctl type: operation, datapath access */
#define DSL_PMI_IOC_TYPE_DP  'P'

/** Ioctl type: operation, dynamic rate reporting access */
#define DSL_PMI_IOC_TYPE_DRR  'R'

/** Ioctl type: operation, EOC Transparent Forwarding (TFW) Datagram handling */
#define DSL_PMI_IOC_TYPE_TFW  'T'


/* --------------------------------------------------------------------------
   Driver-related ioctl commands for setup and initialization (no HW setup required)
*/

/**
   Returns the version information

   This function returns the driver version in the format of a version string and
   additional in the format of a 32-bit hex value of the following form:
      [REVISION][FEATURE][MINOR][BUILD]

\remarks
   The BUILD number is only for internal use.

\param version Pointer to \ref dsl_pmi_ioctl_drv_version_s.

\code
   struct dsl_pmi_ioctl_drv_version_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drv_version_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drv_version_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRV_VERSION_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DRV_VERSION_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV,  0x00, struct dsl_pmi_ioctl_drv_version_s)

/**
   Returns the error/return code string.

   This function returns for a given error/return code the corresponding string.

\param version Pointer to \ref dsl_pmi_ioctl_drv_retcode_s.

\code
   struct dsl_pmi_ioctl_drv_retcode_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drv_retcode_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drv_retcode_s);
   ioctl_arg.retcode = retcode;
   ioctl_arg.bufsize = bufsize;
   ioctl_arg.p_buffer = p_buf;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRV_RETCODE_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DRV_RETCODE_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV,  0x01, struct dsl_pmi_ioctl_drv_retcode_s)


/**
   Sets the PCIe Interface data.

   This function set the PCIe Interface data via ioclt.
   Normally the data are probed by the PCIe Endpoint Driver and are provided
   vie a corresponding platform device.

\remarks
   For testing or bring up.

\param config_set Pointer to \ref dsl_pmi_ioctl_drv_config_set_s.

\code
   struct dsl_pmi_ioctl_pcie_if_data_set_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_pcie_if_data_set_s));

   ioctl_arg.pci_vendor_id = <vendor ID>;
   ioctl_arg.pci_device_id = <device ID to select the interface>;
   ioctl_arg.phy_addr = <PCIe physical address>;
   ioctl_arg.phy_mem_size__byte = <PCIe physical address window>;
   ioctl_arg.virt_addr = <PCIe virtual address>;
   ioctl_arg.irq = <supported MSI>;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_pcie_if_data_set_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_PCIE_IF_DATA_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_PCIE_IF_DATA_SET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DRV, 0x02, struct dsl_pmi_ioctl_pcie_if_data_set_s)


/**
   Returns the PCIe Interface data.

   This function returns the PCIe Interface data for the selected PCIe interface.

\param config_get Pointer to \ref dsl_pmi_ioctl_pcie_if_data_get_s.

\code
   struct dsl_pmi_ioctl_pcie_if_data_get_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_pcie_if_data_get_s));
   ioctl_arg.pci_device_id = <device ID to select the interface>;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_pcie_if_data_get_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_PCIE_IF_DATA_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_PCIE_IF_DATA_GET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DRV, 0x03, struct dsl_pmi_ioctl_pcie_if_data_get_s)


/**
   Sets the driver configuration.

   This function does the basic driver configuration. This setup has to be
   done once at the beginning.

\remarks
   Additionally, some interface checks are done. Therefore, the following
   constant values out of this interface file must be set:
   - last cmd id for driver commands (\ref DSL_PMI_IOCTL_DRV_CMD_LAST_ENTRY).
   - last cmd id for device commands (\ref DSL_PMI_IOCTL_DEV_CMD_LAST_ENTRY).
   - last cmd id for operation commands (\ref DSL_PMI_IOCTL_OP_CMD_LAST_ENTRY).
   - last cmd id for datapath commands (\ref DSL_PMI_IOCTL_DP_CMD_LAST_ENTRY).
   - last cmd id for drr commands (\ref DSL_PMI_IOCTL_DRR_CMD_LAST_ENTRY).

\remarks
   Additional hints:
   - After the configuration the setup is fixed (marked as LOCKED). For changes,
     a reload of the driver is necessary.
   - The intention of the IF checks is to detect version mismatches of the driver
     and the user software.

\param config_set Pointer to \ref dsl_pmi_ioctl_drv_config_set_s.

\code
   struct dsl_pmi_ioctl_drv_config_set_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drv_config_set_s));
   ioctl_arg.n_used_devices = (unsigned char)n_devs;
   ioctl_arg.drvcmd_last = DSL_PMI_IOCTL_DRV_CMD_LAST_ENTRY;
   ioctl_arg.devcmd_last = DSL_PMI_IOCTL_DEV_CMD_LAST_ENTRY;
   ioctl_arg.opcmd_last = DSL_PMI_IOCTL_OP_CMD_LAST_ENTRY;
   ioctl_arg.dpcmd_last = DSL_PMI_IOCTL_DP_CMD_LAST_ENTRY;
   ioctl_arg.drrcmd_last = DSL_PMI_IOCTL_DRR_CMD_LAST_ENTRY;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drv_config_set_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRV_CONFIG_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DRV_CONFIG_SET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DRV, 0x04, struct dsl_pmi_ioctl_drv_config_set_s)

/**
   Returns the driver configuration.

   This function returns the current basic driver configuration.

\remarks
   The settings are:
   - Features: driver features from the compilation.
   - Locked: configuration status;
   - Max. devices: max. number of supported devices (compile option);
   - Used devices: used number of devices (set by \ref FIO_DSL_PMI_DRV_CONFIG_SET).

\param config_get Pointer to \ref dsl_pmi_ioctl_drv_config_get_s.

\code
   struct dsl_pmi_ioctl_drv_config_get_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drv_config_get_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drv_config_get_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRV_CONFIG_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DRV_CONFIG_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV,  0x05, struct dsl_pmi_ioctl_drv_config_get_s)

/**
   This function changes the debug level of the driver.

   The debug printouts are controlled by the level, which functions like a threshold.

\remarks
   The following levels can be set:
   - LOW: print out all information (detailed debugging, see \ref DSL_PMI_DBG_LEVEL_LOW);
   - NORMAL: print out error and single events (for verification,
     see \ref DSL_PMI_DBG_LEVEL_NORMAL);
   - HIGH: print out error and only important single events (operation,
     see \ref DSL_PMI_DBG_LEVEL_HIGH);
   - OFF: no printouts (see \ref DSL_PMI_DBG_LEVEL_OFF).


\param dbg_level Pointer to \ref dsl_pmi_ioctl_drv_dbg_level_s.

\code
   struct dsl_pmi_ioctl_drv_dbg_level_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drv_dbg_level_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drv_dbg_level_s);
   ioctl_arg.level = (unsigned int)n_level;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRV_DEBUGLEVEL_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG
*/
#define FIO_DSL_PMI_DRV_DEBUGLEVEL_SET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DRV,  0x06, struct dsl_pmi_ioctl_drv_dbg_level_s)

/**
   Returns the level of debug outputs.

   The debug printouts are controlled by the level, which functions like a threshold.

   The following levels can be set: LOW: print out all information
   (detailed debugging, see \ref DSL_PMI_DBG_LEVEL_LOW);
   NORMAL: print out error and single events (for verification,
   see \ref DSL_PMI_DBG_LEVEL_NORMAL);
   HIGH: print out error and only important single events (operation,
   see \ref DSL_PMI_DBG_LEVEL_HIGH);
   OFF: no printouts (see \ref DSL_PMI_DBG_LEVEL_OFF).

\remarks

\param dbg_level Pointer to \ref dsl_pmi_ioctl_drv_dbg_level_s.

\code
   struct dsl_pmi_ioctl_drv_dbg_level_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drv_dbg_level_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drv_dbg_level_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRV_DEBUGLEVEL_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG
*/
#define FIO_DSL_PMI_DRV_DEBUGLEVEL_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV,  0x07, struct dsl_pmi_ioctl_drv_dbg_level_s)

/**
   Sets the device-specific settings (MEI mode).

   To access and use a VRX618 device, the driver requires the following information:
   - Physical base address to access the device PMI register block;
   - IRQ, selects the IRQ within the OS or selects the active or passive polling mode.

\remarks
   The driver takes the physical base address and tries to detect the VINAX IVE1000 device
   at this location. If a device has been found, the settings are fixed. For changes, a
   reload of the driver is necessary.

\remarks
   Interrupt modes:
   - Active Polling Mode (IRQ=99):
     An internal driver thread (task) will be started which actively polls
     for new available interrupts and performs the interrupt processing.
   - Passive Polling Mode (IRQ=0):
     No active part (thread). Here, with each user action (ioctl call),
     the interrupts are polled.

\param dev_config Pointer to \ref dsl_pmi_ioctl_dev_config_s.

\code
   struct dsl_pmi_ioctl_dev_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_config_s));
   ioctl_arg.base_addr = (unsigned int)base_addr;
   ioctl_arg.n_irq = (unsigned int)irq_num;
   ioctl_arg.autostart = autostart;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_config_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_CONFIG_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DEV_CONFIG_SET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DRV,  0x08, struct dsl_pmi_ioctl_dev_config_s)

/**
   Returns the device-specific settings (PCI mode).

\param dev_config Pointer to \ref dsl_pmi_ioctl_dev_config_s.

\code
   struct dsl_pmi_ioctl_dev_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_config_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_config_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_CONFIG_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DEV_CONFIG_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV, 0x09, struct dsl_pmi_ioctl_dev_config_s)

/**
   Sets the device control settings.

   Currently the following common device settings are available:
   - mtrace: control for the per device message tracer.

\param dev_control Pointer to \ref dsl_pmi_ioctl_dev_control_s.

\code
   struct dsl_pmi_ioctl_dev_control_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_control_s));
   ioctl_arg.mtrace = (unsigned int)mtrace;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_control_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_CONTROL_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DEV_CONTROL_SET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DRV, 0x0A, struct dsl_pmi_ioctl_dev_control_s)

/**
   Returns the device control settings.

   Currently the following common device settings are available:
   - mtrace: control for the per device message tracer.

\param dev_control Pointer to \ref dsl_pmi_ioctl_dev_control_s.

\code
   struct dsl_pmi_ioctl_dev_control_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_control_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_control_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_CONTROL_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DEV_CONTROL_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV, 0x0B, struct dsl_pmi_ioctl_dev_control_s)


/**
   Returns the driver and device status.

\param dev_config Pointer to \ref dsl_pmi_ioctl_dev_status_s.

\code
   struct dsl_pmi_ioctl_dev_status_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_status_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_status_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_STATUS_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DEV_STATUS_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV,  0x0C, struct dsl_pmi_ioctl_dev_status_s)

/** Sets the settings for autonomous message handling

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DEV_AUTOMSG_CTRL_SET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DRV, 0x0D, struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s)

/** Returns the settings for autonomous message handling

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DEV_AUTOMSG_CTRL_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV, 0x0E, struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s)

/**
   This function sets/gets some global driver settings (for debugging).

\remarks
   Values set with -1 are ignored.

\param glb_config Pointer to \ref dsl_pmi_ioctl_glb_config_s.

\code
   struct dsl_pmi_ioctl_glb_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_glb_config_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_glb_config_s);
   ioctl_arg.to_msg_send_ms = (unsigned int)msg_send_timeout_ms;
   ioctl_arg.to_fw_init_ms  = (unsigned int)fw_init_timeout_ms;
   ioctl_arg.to_block  = (unsigned int)block_timeout;
   ioctl_arg.wt_rst_ms = (unsigned int)waittime_after_reset_ms;
   ioctl_arg.ct_sleep_ms = (unsigned int)sleep_cycle_time_ms;
   ioctl_arg.ct_ptask_ms = (unsigned int)polling_task_cycle_time_ms;

   retval = ioctl(dev_fd, FIO_DSL_PMI_GLB_CONFIG, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG
*/
#define FIO_DSL_PMI_GLB_CONFIG \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DRV,  0x0F, struct dsl_pmi_ioctl_glb_config_s)

/**
   Triggers a driver warmstart.
   Checks the current device status. If the device is running and a valid FW is
   found (valid mailbox descriptor), the driver will enter the device operation state.

\param dev_config Pointer to \ref dsl_pmi_ioctl_dev_warmstart_s.

\code
   struct dsl_pmi_ioctl_dev_warmstart_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_warmstart_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_warmstart_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_WARMSTART, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return The current driver state (ioctl struct) and return value as follows:
   - 0: if successful
   - An error code in case of error


\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DEV_WARMSTART \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DRV,  0x10, struct dsl_pmi_ioctl_dev_warmstart_s)

/**
   Inter Chip Bus (ICB) configuration.
   Setup the ICB configuration and calculates the register values out from
   the given TX/RX delay settings.

\param dev_config Pointer to \ref dsl_pmi_ioctl_icb_config_s.

\code
   struct dsl_pmi_ioctl_icb_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_icb_config_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_icb_config_s);
   ioctl_arg.icb_cntrl = <startup cfg>
   ioctl_arg.icb_tx_del_ps = <TX clock delay [ps]>
   ioctl_arg.icb_rx_del_ps = <RX clock delay [ps]>

   retval = ioctl(dev_fd, FIO_DSL_PMI_ICB_CFG_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follow:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_ICB_CFG_SET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DRV,  0x11, struct dsl_pmi_ioctl_icb_config_s)


/**
   Returns Inter Chip Bus (ICB) configuration.

\param dev_config Pointer to \ref dsl_pmi_ioctl_icb_config_s.

\code
   struct dsl_pmi_ioctl_icb_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_icb_config_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_icb_config_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_ICB_CFG_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Returns the ICB config and return value as follow:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_ICB_CFG_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV,  0x12, struct dsl_pmi_ioctl_icb_config_s)

/**
   Returns the status if the PSS sub system.

\param dev_config Pointer to \ref dsl_pmi_ioctl_pss_status_s.

\code
   struct dsl_pmi_ioctl_pss_status_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_pss_status_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_pss_status_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_PSS_STATUS_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Returns the PSS status
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_PSS_STATUS_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV,  0x13, struct dsl_pmi_ioctl_pss_status_s)

/**
   Returns the device instance status information.

\param dev_inst_status Pointer to \ref dsl_pmi_ioctl_dev_inst_status_s.

\code
   struct dsl_pmi_ioctl_dev_inst_status_s ioctl_arg;
   struct dsl_pmi_ioctl_inst_data_s inst_data[5];

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_inst_status_s));
   memset(inst_data, 0x0, sizeof(struct dsl_pmi_ioctl_inst_data_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_inst_status_s);
   ioctl_arg.n_inst_data = 5;
   ioctl_arg.p_inst_data = inst_data;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_INST_STATUS_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG
*/
#define FIO_DSL_PMI_DEV_INST_STATUS_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV, 0x14, struct dsl_pmi_ioctl_dev_inst_status_s)

/**
Reset and cleanup device configuration to init state.

\param cntrl Pointer to \ref dsl_pmi_ioctl_cntrl_s.

\code
	struct dsl_pmi_ioctl_cntrl_s ioctl_arg;

	pmios_memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_cntrl_s));
	ioctl_arg.nlength = sizeof(struct dsl_pmi_ioctl_cntrl_s);

	retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_CONFIG_RESET, (DSL_PMI_IOCTL_ARG)&ioctl_arg);
\endcode

\return Returns if device went back to init state.
- 0: if successful
- An error code in case of error

\remarks
	Function compatible on multiple devices scenario.

\ingroup DRV_PMI_COMMON
*/


#define FIO_DSL_PMI_DEV_CONFIG_RESET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DRV,  0x15, struct dsl_pmi_ioctl_cntrl_s)


/**
   Returns the ICB status information.

\param icb_status Pointer to \ref dsl_pmi_ioctl_icb_status_s.

\code
   struct dsl_pmi_ioctl_icb_status_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_icb_status_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_icb_status_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_ICB_STATUS_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG
*/
#define FIO_DSL_PMI_ICB_STATUS_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV, 0x16, struct dsl_pmi_ioctl_icb_status_s)


/* IO driver commands: last command entry (dummy).
   The command indexes (numbers) must be in a incremetal and continoues order
   (no gaps are allowed). The last entry must always set to the last command
   index and is used for verification and validation.
*/
#define FIO_DSL_PMI_DRV_CMD_LAST \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRV,  0x17, union dsl_pmi_ioctl_args_u)

/* --------------------------------------------------------------------------
   Device-related ioctl commands for setup and initialization (HW setup required)
*/

/**
   Returns the driver and interface statistics.

\remarks
   Depends on the driver compilation options (for more details, refer to drv_dsl_pmi_config.h)

\param dev_statistic Pointer to \ref dsl_pmi_ioctl_dev_statistic_s.

\code
   struct dsl_pmi_ioctl_dev_statistic_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_statistic_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_statistic_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_STATISTIC_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG
*/
#define FIO_DSL_PMI_DEV_STATISTIC_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x00, struct dsl_pmi_ioctl_dev_statistic_s)

/**
   Write to a MDI register.

   This function allows direct access to the VRX618 MDI register.

\param mei_reg Pointer to \ref dsl_pmi_ioctl_dev_reg_s.

\code
   struct dsl_pmi_ioctl_dev_reg_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_reg_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_reg_s);
   ioctl_arg.reg_idx = (unsigned int)reg_idx;
   ioctl_arg.reg_value = (unsigned int)wr_value;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_REG_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_REG_SET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x01, struct dsl_pmi_ioctl_dev_reg_s)

/**
   Read from a MDI register.

   This function allows direct access to the VRX618 MDI register.

\param mei_reg Pointer to \ref dsl_pmi_ioctl_dev_reg_s.

\code
   struct dsl_pmi_ioctl_dev_reg_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_reg_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_reg_s);
   ioctl_arg.reg_idx = (unsigned int)reg_idx;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_REG_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_REG_GET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x02, struct dsl_pmi_ioctl_dev_reg_s)

/**
   Write to the VRX618 MDI Device with the MDI debug functionality.

   This function allows debug access to the VRX618 MDI device.

\param mei_dbg Pointer to \ref dsl_pmi_ioctl_dev_mdi_dbg_s.

\code
   struct dsl_pmi_ioctl_dev_mdi_dbg_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_mdi_dbg_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_mdi_dbg_s);
   ioctl_arg.dbg_addr = (unsigned int)dbg_addr;
   ioctl_arg.datasize_32 = (unsigned int)datasize_32;
   ioctl_arg.pdata_32 = (unsigned int *)pdata_32;
   ioctl_arg.dbg_dest = dbg_dest;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_MDIDBG_WRITE, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_MDIDBG_WRITE \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x03, struct dsl_pmi_ioctl_dev_mdi_dbg_s)

/**
   Read from the VRX618 MDI Device with the MDI debug functionality.

   This function allows debug access to the VRX618 MDI Device.

\param mei_dbg Pointer to \ref dsl_pmi_ioctl_dev_mdi_dbg_s.

\code
   struct dsl_pmi_ioctl_dev_mdi_dbg_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_mdi_dbg_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_mdi_dbg_s);
   ioctl_arg.dbg_addr = (unsigned int)dbg_addr;
   ioctl_arg.pss_sel = (unsigned int)pss_sel;
   ioctl_arg.datasize_32 = (unsigned int)datasize_32;
   ioctl_arg.pdata_32 = (unsigned int *)pdata_32;
   ioctl_arg.dbg_dest = dbg_dest;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_MDIDBG_READ, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_MDIDBG_READ \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x04, struct dsl_pmi_ioctl_dev_mdi_dbg_s)

/**
   Write to the VRX618 MDI Device Memory via PCI access.

   This function allows access to the VRX618 MDI Device Memory.

\param dma Pointer to \ref dsl_pmi_ioctl_dev_mem_access_s.

\code
   struct dsl_pmi_ioctl_dev_mem_access_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_mem_access_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_mem_access_s);
   ioctl_arg.dmaaddr = (unsigned int)dmaaddr;
   ioctl_arg.datasize_32 = (unsigned int)datasize_32;
   ioctl_arg.pdata_32 = (unsigned int *)pdata_32;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_MEM_WRITE, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_MEM_WRITE \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x05, struct dsl_pmi_ioctl_dev_mem_access_s)

/**
   Read from the VRX618 MDI Device Memory via PCI access.

   This function allows access to the VRX618 MDI Device Memory.

\param dma Pointer to \ref dsl_pmi_ioctl_dev_mem_access_s.

\code
   struct dsl_pmi_ioctl_dev_mem_access_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_mem_access_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_mem_access_s);
   ioctl_arg.dmaaddr = (unsigned int)dmaaddr;
   ioctl_arg.datasize_32 = (unsigned int)datasize_32;
   ioctl_arg.pdata_32 = (unsigned int *)pdata_32;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_MEM_READ, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_MEM_READ \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x06, struct dsl_pmi_ioctl_dev_mem_access_s)

/**
   Reset VRX618 MDI Device.

   The reset is triggered via the MDI register. Therefore, the driver activates and
   deactivates the corresponding reset pins. After each change, the driver waits
   for a dedicated time (config option, see drv_dsl_pmi_config.h)

\remarks
   To select a device, the user can provide a select mask. Each bit location in this
   mask represents the corresponding device. If the command was successful, the
   driver will clear the bit (on success, the returned mask must be zero).

   The used device will always be added to the mask by the driver.

\param dev_reset Pointer to \ref dsl_pmi_ioctl_dev_reset_s.

\code
   struct dsl_pmi_ioctl_dev_reset_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_reset_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_reset_s);
   ioctl_arg.dev_mask = dev_mask;
   ioctl_arg.resetcmd = (dsl_pmi_ioctl_reset_mode_e)reset_cmd;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_RESET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_RESET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x07, struct dsl_pmi_ioctl_dev_reset_s)

/**
   Do a firmware download to the VRX618 MDI Device.

   This function interprets and uploads a given firmware binary to the device.
   After this, the device will be started.

\remarks
   To ensure a dedicated state, the driver will first perform a reset.

\param fw_download Pointer to \ref dsl_pmi_ioctl_dev_fw_download_s.

\code
   struct dsl_pmi_ioctl_dev_fw_download_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_fw_download_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_download_s);
   ioctl_arg.fw_file.filesize_byte = (unsigned int)filesize;
   ioctl_arg.fw_file.pfileimage = (unsigned char *)p_image;
   ioctl_arg.dl_cntrl = (unsigned int)dl_cntrl;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_FW_DOWNLOAD, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_FW_DOWNLOAD \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x08, struct dsl_pmi_ioctl_dev_fw_download_s)


/**
   Performs driver and device test.

   There are driver built-in tests and methods available which allow testing of
   the DSL PMI device access.

\remarks
   Test type:
   - Range test: allow testing of a user-given memory range
   - Built-In Test: performs default access tests over selected memory banks

\remarks
   To set up a range test, the user can select:
   - Test Mode:
     AUTOINC: wr/rd use the auto-increment of the MEI interface
     AUTOINC-TOGGLE: single wr/rd, toggle the access type, auto-increment
     SINGLE: single wr/rd, address increment done by the test
   - Access type: read and write method (MEI DMA or MEI debug)
   - The used test pattern
   - Immediately DX access check (break immediately if an error occurs)
   - Memory start address and size
   - Test loops

\remarks
   To setup a built-in test, the user can select:
   - RANGE: access test on the selected memory banks
   - BORDER: access test of the memory bank borders on the selected memory banks
   - MPAGE: access test of the memory page borders on the selected memory banks

\remarks
   The test might corrupt the current device state. A reset will be necessary.

\param version Pointer to \ref dsl_pmi_ioctl_dev_test_control_s.

\code
   struct dsl_pmi_ioctl_dev_test_control_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_test_control_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_test_control_s);
   ioctl_arg.tmode = tmode;
   ioctl_arg.tcontrol = tcontrol;
   ioctl_arg.taddr = taddr;
   ioctl_arg.tsize_byte = tsize_byte;
   ioctl_arg.tpattern = tpattern;
   ioctl_arg.tloops = tloop;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_TEST_CNTRL, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG
*/
#define FIO_DSL_PMI_DEV_TEST_CNTRL \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DEV,  0x09, struct dsl_pmi_ioctl_dev_test_control_s)



/**
   Write to the VRX618 Device Memory via PCI access (IO 32 Access).

   This function allows access to the VRX618 Device Memory.

\param dma Pointer to \ref dsl_pmi_ioctl_dev_mem_access_s.

\code
   struct dsl_pmi_ioctl_dev_mem_access_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_mem_access_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_mem_access_s);
   ioctl_arg.dmaaddr = (unsigned int)dmaaddr;
   ioctl_arg.datasize_32 = (unsigned int)datasize_32;
   ioctl_arg.pdata_32 = (unsigned int *)pdata_32;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_MEM_WRITE_IO32, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_MEM_WRITE_IO32 \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x0A, struct dsl_pmi_ioctl_dev_mem_access_s)

/**
   Read from the VRX618 Device Memory via PCI access (IO 32 Access).

   This function allows access to the VRX618 Device Memory.

\param dma Pointer to \ref dsl_pmi_ioctl_dev_mem_access_s.

\code
   struct dsl_pmi_ioctl_dev_mem_access_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_mem_access_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_mem_access_s);
   ioctl_arg.dmaaddr = (unsigned int)dmaaddr;
   ioctl_arg.datasize_32 = (unsigned int)datasize_32;
   ioctl_arg.pdata_32 = (unsigned int *)pdata_32;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_MEM_READ_IO32, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_MEM_READ_IO32 \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x0B, struct dsl_pmi_ioctl_dev_mem_access_s)

/**
   Release the device debug stream configuration.

   The allocated setup and FIFO buffer memory is released.

\param dev_dbst_config Pointer to \ref dsl_pmi_ioctl_dbst_cfg_release_s.

\code
   struct dsl_pmi_ioctl_dbst_cfg_release_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dbst_cfg_release_s));
   ioctl_arg.rel_ctrl = rel_ctrl;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DBST_CFG_RELEASE, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DBST_CFG_RELEASE \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x0C, struct dsl_pmi_ioctl_dbst_cfg_release_s)


/**
   Reset the device debug stream.
   Reset the FIFO buffer and statistics (on demand)

\param dev_dbst_config Pointer to \ref dsl_pmi_ioctl_dbst_dev_reset_s.

\code
   struct dsl_pmi_ioctl_dbst_dev_reset_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dbst_dev_reset_s));
   ioctl_arg.rst_ctrl = rst_ctrl;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DBST_CFG_RELEASE, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DBST_CFG_RESET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x0D, struct dsl_pmi_ioctl_dbst_dev_reset_s)


/**
   Setup the device debug stream settings.

   Therefore the required memory is allocated to setup a debug stream FIFO buffer.

\remarks
   To reconfigure the FIFO buffer size a existing configuration will be released.

\param dev_dbst_config Pointer to \ref dsl_pmi_ioctl_dbst_dev_config_s.

\code
   struct dsl_pmi_ioctl_dbst_dev_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dbst_dev_config_s));
   ioctl_arg.set_ctrl = set_ctrl;
   ioctl_arg.e_dbst_op_mode = dbst_op_mode;
   ioctl_arg.fifo_buf_size = fifo_buf_size;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_dev_config_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DBST_DEV_CONFIG_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DBST_DEV_CONFIG_SET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x0E, struct dsl_pmi_ioctl_dbst_dev_config_s)


/**
   Returns the device debug stream settings.

\param dev_config Pointer to \ref dsl_pmi_ioctl_dbst_dev_config_s.

\code
   struct dsl_pmi_ioctl_dbst_dev_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dbst_dev_config_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_dev_config_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_CONFIG_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DBST_DEV_CONFIG_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x0F, struct dsl_pmi_ioctl_dbst_dev_config_s)

/**
   Start the device debug streams.

\remarks
   To reconfigure the FIFO buffer size a existing configuration will be released.

\param dev_dbst_config Pointer to \ref dsl_pmi_ioctl_dbst_start_stop_s.

\code
   struct dsl_pmi_ioctl_dbst_start_stop_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dbst_start_stop_s));
   ioctl_arg.start_stop_ctrl = start_stop_ctrl;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_start_stop_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DBST_DEV_START, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DBST_DEV_START \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x10, struct dsl_pmi_ioctl_dbst_start_stop_s)


/**
   Stop the device debug streams.

\remarks
   To reconfigure the FIFO buffer size a existing configuration will be released.

\param dev_dbst_config Pointer to \ref dsl_pmi_ioctl_dbst_start_stop_s.

\code
   struct dsl_pmi_ioctl_dbst_start_stop_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dbst_start_stop_s));
   ioctl_arg.start_stop_ctrl = start_stop_ctrl;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_start_stop_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DBST_DEV_START, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DBST_DEV_STOP \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x11, struct dsl_pmi_ioctl_dbst_start_stop_s)


/**
   Read out the debug stream FIFO buffer.
   This icotl allows to read out the received and accumulated debug stream data
   out from the internal FIFO buffer.
   Therefore a return buffer must be provided and to control the read (blocking, non-blocking)
   a max number of messages and a timeout value can be set.

\remarks
   The buffer must have a minimal size of "MAX Debug Stream Message Size"

\param dev_config Pointer to \ref dsl_pmi_ioctl_dbst_user_data_get_s.

\code
   struct dsl_pmi_ioctl_dbst_user_data_get_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dbst_user_data_get_s));

   ioctl_arg.max_msg_read = max_msg_read;
   ioctl_arg.timeout_ms = timeout_ms;
   ioctl_arg.buf_size = buf_size;
   ioctl_arg.p_data_buf = p_data_buf;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_user_data_get_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_CONFIG_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

   The ioctl call updates max_msg_read and buf_size with the corresponding return values:
   - max_msg_read returns the number of found and returned messages.
   - buf_size returns the total size of all returned messages.


\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DBST_USER_DATA_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x12, struct dsl_pmi_ioctl_dbst_user_data_get_s)

/**
   Setup and write the FW debug stream sonfiguration.

   The configuration is set within the driver and will be written to the FW (msg send)


\param dbst_fw_config Pointer to \ref dsl_pmi_ioctl_dbst_fw_config_s.

\code
   struct dsl_pmi_ioctl_dbst_fw_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dbst_fw_config_s));
   ioctl_arg.dbg_stream_cfg[0] = dbg_stream_cfg_0;
   ioctl_arg.dbg_stream_cfg[1] = dbg_stream_cfg_1;
   ioctl_arg.dbg_stream_cfg[2] = dbg_stream_cfg_2;
   ioctl_arg.dbg_stream_cfg[3] = dbg_stream_cfg_3;
   ioctl_arg.dbg_stream_cfg[4] = dbg_stream_cfg_4;
   ioctl_arg.dbg_stream_cfg[5] = dbg_stream_cfg_5;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_fw_config_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DBST_FW_CONFIG_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DBST_FW_CONFIG_SET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x13, struct dsl_pmi_ioctl_dbst_fw_config_s)

/**
   Returns the FW debug stream configuration stored within the driver.

\param dbst_fw_config Pointer to \ref dsl_pmi_ioctl_dbst_fw_config_s.

\code
   struct dsl_pmi_ioctl_dbst_fw_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dbst_fw_config_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_fw_config_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DBST_FW_CONFIG_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_COMMON
*/
#define FIO_DSL_PMI_DBST_FW_CONFIG_GET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x14, struct dsl_pmi_ioctl_dbst_fw_config_s)

/**
   Returns the device debug stream statistics.

\remarks
   Depends on the driver compilation options (for more details, refer to drv_dsl_pmi_config.h)

\param dev_dbst_statistic Pointer to \ref dsl_pmi_ioctl_dbst_dev_statistic_s.

\code
   struct dsl_pmi_ioctl_dbst_dev_statistic_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dbst_dev_statistic_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_dev_statistic_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DBST_DEV_STATISTIC_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG
*/

#define FIO_DSL_PMI_DBST_DEV_STATISTIC_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x15, struct dsl_pmi_ioctl_dbst_dev_statistic_s)

/**
   Create a device event insert.

   This function creates a thread to insert time-based events from user input.
   Therefore it allocates memory to store event messages information (up to 64kb).

\remarks
   Depends on the driver compilation options (for more details, refer to drv_dsl_pmi_config.h)

\param evt_ins_create Pointer to \ref dsl_pmi_ioctl_evt_ins_create_s.

\code
   struct dsl_pmi_ioctl_evt_ins_create_s ioctl_arg;

   pmios_memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_evt_ins_create_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_create_s);
   ioctl_arg.buf_size = ins_evt_buff_size;
   ioctl_arg.timestamp = timestamp;
   if (loopcount == 0) { ioctl_arg.loopcnt = 1; }
   else { ioctl_arg.loopcnt = loopcount; }
   ioctl_arg.p_evt_ins_hdr = (struct dsl_drv_pmi_evt_ins_hdr_s*) p_evt_ins_hdr_buf;

   retval = pmios_device_control(dev_fd, FIO_DSL_PMI_EVT_INS_CREATE, (PMI_IOCTL_ARG)&ioctl_arg);
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG

*/
#define FIO_DSL_PMI_EVT_INS_CREATE \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x16, struct dsl_pmi_ioctl_evt_ins_create_s)

/**
   Starts device event insert

   This funtion will start the device event insert thread from the beginning of data.

\remarks
   Depends on the driver compilation options (for more details, refer to drv_dsl_pmi_config.h)

\param evt_ins_start_stop Pointer to \ref dsl_pmi_ioctl_evt_ins_start_stop_s.

\code
   struct dsl_pmi_ioctl_evt_ins_start_stop_s ioctl_arg;

   pmios_memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_evt_ins_start_stop_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_start_stop_s);
   retval = pmios_device_control(dev_fd, FIO_DSL_PMI_EVT_INS_START, (PMI_IOCTL_ARG)&ioctl_arg);
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG

*/
#define FIO_DSL_PMI_EVT_INS_START \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV, 0x17, struct dsl_pmi_ioctl_evt_ins_start_stop_s)

/**
   Stops device event insert

   This funtion will stop the device event insert thread and reset counters to data beginning.

\remarks
   Depends on the driver compilation options (for more details, refer to drv_dsl_pmi_config.h)

\param evt_ins_start_stop Pointer to \ref dsl_pmi_ioctl_evt_ins_start_stop_s.

\code
   struct dsl_pmi_ioctl_evt_ins_start_stop_s ioctl_arg;

   pmios_memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_evt_ins_start_stop_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_start_stop_s);
   retval = pmios_device_control(dev_fd, FIO_DSL_PMI_EVT_INS_STOP, (PMI_IOCTL_ARG)&ioctl_arg);
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG

*/
#define FIO_DSL_PMI_EVT_INS_STOP \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV, 0x18, struct dsl_pmi_ioctl_evt_ins_start_stop_s)

/**
   Pauses device event insert

   This funtion will pause the device event insert thread.

\remarks
   Depends on the driver compilation options (for more details, refer to drv_dsl_pmi_config.h)

\param evt_ins_pause_resume Pointer to \ref dsl_pmi_ioctl_evt_ins_pause_resume_s.

\code
   struct dsl_pmi_ioctl_evt_ins_pause_resume_s ioctl_arg;

   pmios_memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_evt_ins_pause_resume_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_pause_resume_s);
   retval = pmios_device_control(dev_fd, FIO_DSL_PMI_EVT_INS_PAUSE, (PMI_IOCTL_ARG)&ioctl_arg);
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG

*/
#define FIO_DSL_PMI_EVT_INS_PAUSE \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV, 0x19, struct dsl_pmi_ioctl_evt_ins_pause_resume_s)

/**
   resumes device event insert

   This funtion will resume the device event insert thread, running from the point it was paused.

\remarks
   Depends on the driver compilation options (for more details, refer to drv_dsl_pmi_config.h)

\param evt_ins_pause_resume Pointer to \ref dsl_pmi_ioctl_evt_ins_pause_resume_s.

\code
   struct dsl_pmi_ioctl_evt_ins_pause_resume_s ioctl_arg;

   pmios_memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_evt_ins_pause_resume_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_pause_resume_s);
   retval = pmios_device_control(dev_fd, FIO_DSL_PMI_EVT_INS_RESUME, (PMI_IOCTL_ARG)&ioctl_arg);
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG

*/
#define FIO_DSL_PMI_EVT_INS_RESUME \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV, 0x1A, struct dsl_pmi_ioctl_evt_ins_pause_resume_s)

/**
   Releases device event insert

   This function will release data stored on creation and stop event insert thread, if running.

\remarks
   Depends on the driver compilation options (for more details, refer to drv_dsl_pmi_config.h)

\param evt_ins_release Pointer to \ref dsl_pmi_ioctl_evt_ins_release_s.

\code
   struct dsl_pmi_ioctl_evt_ins_release_s ioctl_arg;

   pmios_memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_evt_ins_release_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_release_s);
   retval = pmios_device_control(dev_fd, FIO_DSL_PMI_EVT_INS_RELEASE, (PMI_IOCTL_ARG)&ioctl_arg);
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG

*/
#define FIO_DSL_PMI_EVT_INS_RELEASE \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV, 0x1B, struct dsl_pmi_ioctl_evt_ins_release_s)



/**
   Returns the driver event status information.


\param dev_evt_status Pointer to \ref dsl_pmi_ioctl_dev_evt_status_s.

\code
   struct dsl_pmi_ioctl_dev_evt_status_s ioctl_arg;
   struct dsl_pmi_ioctl_inst_evt_data_s inst_evt_data[5];

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_evt_status_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_evt_status_s);
   ioctl_arg.n_inst_evt_data = 5;
   ioctl_arg.p_inst_evt_data = inst_evt_data;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_EVT_STATUS_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEBUG
*/
#define FIO_DSL_PMI_DEV_EVT_STATUS_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x1C, struct dsl_pmi_ioctl_dev_evt_status_s)

/**
   Power Down VRX618 MDI Device.

   The power down is triggered via the Line Driver Interface (GPIO). Therefore,
   the driver deactivates the corresponding GPIO pins.

\remarks
   To select a device, the user can provide a select mask. Each bit location in this
   mask represents the corresponding device. If the command was successful, the
   driver will clear the bit (on success, the returned mask must be zero).

   The used device will always be added to the mask by the driver.

\param dev_power_down Pointer to \ref dsl_pmi_ioctl_dev_power_down_s.

\code
   struct dsl_pmi_ioctl_dev_power_down_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_power_down_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_power_down_s);
   ioctl_arg.dev_mask = dev_mask;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_POWER_DOWN, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_POWER_DOWN \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x1D, struct dsl_pmi_ioctl_dev_power_down_s)

/**
   FW Debug Buffer setup

   The buffer is created on user request,

\param dev_fw_dbg_buf Pointer to \ref dsl_pmi_ioctl_dev_fw_dbg_buf_s.

\code
   struct dsl_pmi_ioctl_fw_dbg_buf_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s);
   ioctl_arg.buffer_size = size;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_FW_DBG_BUF_SETUP, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_FW_DBG_BUF_SETUP \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x1E, struct dsl_pmi_ioctl_dev_fw_dbg_buf_s)

/**
   FW Debug Buffer release

   The buffer is deleted on user request, Should be FW Download persistant.

\param dev_fw_dbg_buf Pointer to \ref dsl_pmi_ioctl_dev_fw_dbg_buf_s.

\code
   struct dsl_pmi_ioctl_fw_dbg_buf_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_FW_DBG_BUF_RELEASE, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_FW_DBG_BUF_RELEASE \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x1F, struct dsl_pmi_ioctl_dev_fw_dbg_buf_s)

/**
   FW Debug Buffer availability set

   The buffer is enabled/disabled on user request,

\param dev_fw_dbg_buf Pointer to \ref dsl_pmi_ioctl_dev_fw_dbg_buf_s.

\code
   struct dsl_pmi_ioctl_fw_dbg_buf_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s);
   ioctl_arg.buffer_enabled = enable_flag;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_FW_DBG_BUF_AVAILABITY_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_FW_DBG_BUF_AVAILABILITY_SET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x20, struct dsl_pmi_ioctl_dev_fw_dbg_buf_s)

/**
   FW Debug Buffer status get

\param dev_fw_dbg_buf Pointer to \ref dsl_pmi_ioctl_dev_fw_dbg_buf_s.

\code
   struct dsl_pmi_ioctl_fw_dbg_buf_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_FW_DBG_BUF_STATUS_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_FW_DBG_BUF_STATUS_GET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x21, struct dsl_pmi_ioctl_dev_fw_dbg_buf_s)

/**
   In case of flash programming, provide an additional "new image”.

\param fw_flash Pointer to \ref dsl_pmi_ioctl_dev_fw_flash_update_s.

\code
   struct dsl_pmi_ioctl_dev_fw_flash_update_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_fw_flash_update_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_flash_update_s);
   ioctl_arg.fw_file.filesize_byte = (unsigned int)filesize;
   ioctl_arg.fw_file.pfileimage = (unsigned char *)p_image;
   ioctl_arg.fw_flash_file.filesize_byte = (unsigned int)flash_filesize;
   ioctl_arg.fw_flash_file.pfileimage = (unsigned char *)p_flash_image;
   ioctl_arg.dl_cntrl = (unsigned int)dl_cntrl;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_FW_FLASH_UPDATE, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_FW_FLASH_UPDATE \
	_IOW_PMI(DSL_PMI_IOC_TYPE_DEV,  0x22, struct dsl_pmi_ioctl_dev_fw_flash_update_s)

/**
   Read from the VRX618 MDI Device Flash Memory via SPI access.

   This function allows access to the VRX618 MDI Device Flash Memory.

\param dma Pointer to \ref dsl_pmi_ioctl_dev_mem_access_s.

\code
   struct dsl_pmi_ioctl_dev_mem_access_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_mem_access_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_mem_access_s);
   ioctl_arg.dmaaddr = (unsigned int)dmaaddr;
   ioctl_arg.datasize_32 = (unsigned int)datasize_32;
   ioctl_arg.pdata_32 = (unsigned int *)pdata_32;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DEV_FLASH_MEM_READ, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_FLASH_MEM_READ \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x23, struct dsl_pmi_ioctl_dev_mem_access_s)

/** Returns the thermal zone temperature

\ingroup DRV_PMI_DEV_COMMON
*/
#define FIO_DSL_PMI_DEV_THERMALZONE_TEMP_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DEV, 0x24, struct dsl_pmi_ioctl_dev_thermalzone_temp_s)

/* IO driver commands: last command entry (dummy).
   The command indexes (numbers) must be in a incremetal and continoues order
   (no gabs are allowed). The last entry must always set to the last command
   index and is used for verification and validation.
*/
#define FIO_DSL_PMI_DEV_CMD_LAST \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DEV,  0x25, union dsl_pmi_ioctl_args_u)


/* --------------------------------------------------------------------------
   Operation related ioctl commands (FW download required)
*/

/**
   Send a message to the VRX618 MDI Device and wait for the acknowledgement.

   This function sets up a message with the given parameters and sends the message
   to the device. After this, the driver waits for the corresponding acknowledgement.

\param message_send Pointer to \ref dsl_pmi_ioctl_dev_message_send_s.

\code
   struct dsl_pmi_ioctl_dev_message_send_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_send_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_message_send_s);
   ioctl_arg.wrmsg.msgid = (unsigned short)msg_id;
   ioctl_arg.wrmsg.control = source_id & 0x00F0;
   ioctl_arg.wrmsg.ppayload = (unsigned short *)p_cmd_payload;
   ioctl_arg.wrmsg.paylsize_byte = cmd_payl_len;
   ioctl_arg.ackmsg.ppayload = (unsigned short *)p_ack_payload;
   ioctl_arg.ackmsg.paylsize_byte = ack_payl_len;

   retval = ioctl(dev_fd, FIO_DSL_PMI_OP_MSG_SEND, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_OP_COMMON
*/
#define FIO_DSL_PMI_OP_MSG_SEND \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_OP, 0x00, struct dsl_pmi_ioctl_dev_message_send_s)

/**
   Write a message to the VRX618 MDI Device.

   This function sets up a message with the given parameters and sends the message
   to the device.

\param message Pointer to \ref dsl_pmi_ioctl_dev_message_s.

\code
   struct dsl_pmi_ioctl_dev_message_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_message_s);
   ioctl_arg.msgid = (unsigned short)msg_id;
   ioctl_arg.control = source_id & 0x00F0;
   ioctl_arg.ppayload = (unsigned short *)p_payload;
   ioctl_arg.paylsize_byte = payload_len;

   retval = ioctl(dev_fd, FIO_DSL_PMI_OP_CMDMSG_WRITE, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_OP_COMMON
*/
#define FIO_DSL_PMI_OP_CMDMSG_WRITE \
	_IOW_PMI(DSL_PMI_IOC_TYPE_OP,  0x01, struct dsl_pmi_ioctl_dev_message_s)

/**
   Check for and read a VRX618 MDI Device ACK message.

   This function checks for an outstanding acknowledgement message and returns
   the message to the user.

\param message Pointer to \ref dsl_pmi_ioctl_dev_message_s.

\code
   struct dsl_pmi_ioctl_dev_message_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_message_s);
   ioctl_arg.ppayload = (unsigned short *)p_payload;
   ioctl_arg.paylsize_byte = payload_len;

   retval = ioctl(dev_fd, FIO_DSL_PMI_OP_ACKMSG_READ, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_OP_COMMON
*/
#define FIO_DSL_PMI_OP_ACKMSG_READ \
	_IOR_PMI(DSL_PMI_IOC_TYPE_OP,  0x02, struct dsl_pmi_ioctl_dev_message_s)

/**
   Check for and read a VRX618 MDI Device autonomous message.

   This function checks for the availability of autonomous messages (events,
   notifications) and returns this to the user.

\param message Pointer to \ref dsl_pmi_ioctl_dev_message_s.

\code
   struct dsl_pmi_ioctl_dev_message_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_message_s);
   ioctl_arg.ppayload = (unsigned short *)p_payload;
   ioctl_arg.paylsize_byte = payload_len;

   retval = ioctl(dev_fd, FIO_DSL_PMI_OP_AUTOMSG_READ, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_OP_COMMON
*/
#define FIO_DSL_PMI_OP_AUTOMSG_READ \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_OP, 0x03, struct dsl_pmi_ioctl_dev_message_s)

/* IO driver commands: last command entry (dummy).
   The command indexes (numbers) must be in a incremetal and continoues order
   (no gabs are allowed). The last entry must always set to the last command
   index and is used for verification and validation.
*/
#define FIO_DSL_PMI_OP_CMD_LAST \
	_IOR_PMI(DSL_PMI_IOC_TYPE_OP,  0x04, union dsl_pmi_ioctl_args_u)


/* --------------------------------------------------------------------------
   Operation related ioctl commands (Datapath driver access)
*/

/**
   Return the config state of the datapath driver.

\remarks
   Therefore the datapath driver must be up and running and must support
   the access functions.

\param dp_dev_cfg_state Pointer to \ref dsl_pmi_ioctl_dp_dev_cfg_state_s.

\code
   struct dsl_pmi_ioctl_dp_dev_cfg_state_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dp_dev_cfg_state_s));
   ioctl_arg.dp_pcie_devif_num = dp_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_dev_cfg_state_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DP_DEV_CFG_STATE_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DP
*/
#define FIO_DSL_PMI_DP_DEV_CFG_STATE_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DP,  0x00, struct dsl_pmi_ioctl_dp_dev_cfg_state_s)


/**
   Set the config state of the datapath driver.

\remarks
   Therefore the datapath driver must be up and running and must support the
   access functions. Further the xDSL / G.Fast FW download must have been done
   before (device state 6)

\param dp_dev_cfg_state Pointer to \ref dsl_pmi_ioctl_dp_dev_cfg_state_s.

\code
   struct dsl_pmi_ioctl_dp_dev_cfg_state_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dp_dev_cfg_state_s));
   ioctl_arg.dp_pcie_devif_num = dp_pcie_devif_num;
   ioctl_arg.dp_dev_cfg_state = dp_dev_cfg_state;
   ioctl_arg.dp_dev_tc_mode = dp_dev_tc_mode;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_dev_cfg_state_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DP_DEV_CFG_STATE_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DP
*/
#define FIO_DSL_PMI_DP_DEV_CFG_STATE_SET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DP,  0x1, struct dsl_pmi_ioctl_dp_dev_cfg_state_s)

/**
   Return the line showtime configuration from the datapath driver.

\remarks
   Therefore the datapath driver must be up and running and must support
   the access functions.

\param dp_showtime_cfg Pointer to \ref dsl_pmi_ioctl_dp_showtime_cfg_s.

\code
   struct dsl_pmi_ioctl_dp_showtime_cfg_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dp_showtime_cfg_s));
   ioctl_arg.dp_pcie_devif_num = dp_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_showtime_cfg_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DP_SHOWTIME_STATE_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DP
*/
#define FIO_DSL_PMI_DP_SHOWTIME_STATE_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DP,  0x02, struct dsl_pmi_ioctl_dp_showtime_cfg_s)


/**
   Set the line showtime configuration within the datapath driver.

\remarks
   Therefore the datapath driver must be up and running and must support the
   access functions. Further the xDSL / G.Fast FW download must have been done
   before (device state 6)

\param dp_showtime_cfg Pointer to \ref dsl_pmi_ioctl_dp_showtime_cfg_s.

\code
   struct dsl_pmi_ioctl_dp_dev_cfg_state_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dp_showtime_cfg_s));
   ioctl_arg.dp_pcie_devif_num = dp_pcie_devif_num;
   ioctl_arg.dp_showtime_cfg = dp_showtime_cfg;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_showtime_cfg_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DP_SHOWTIME_STATE_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DP
*/
#define FIO_DSL_PMI_DP_SHOWTIME_STATE_SET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DP,  0x3, struct dsl_pmi_ioctl_dp_showtime_cfg_s)


/**
   Return the host descriptor counter from the datapath driver.

\remarks
   Therefore the datapath driver must be up and running and must support
   the access functions.

\param dp_host_desc_cnt Pointer to \ref dsl_pmi_ioctl_dp_host_desc_cnt_s.

\code
   struct dsl_pmi_ioctl_dp_host_desc_cnt_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dp_host_desc_cnt_s));
   ioctl_arg.dp_pcie_devif_num = dp_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_host_desc_cnt_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DP_HD_CNT_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DP
*/
#define FIO_DSL_PMI_DP_HD_CNT_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DP, 0x04, struct dsl_pmi_ioctl_dp_host_desc_cnt_s)


/**
   Return the host descriptor counter from the datapath driver.

\remarks
   Therefore the datapath driver must be up and running and must support
   the access functions.

\param dp_activation_cnt Pointer to \ref dsl_pmi_ioctl_dp_activation_cnt_s.

\code
   struct dsl_pmi_ioctl_dp_activation_cnt_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dp_activation_cnt_s));
   ioctl_arg.dp_pcie_devif_num = dp_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_activation_cnt_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DP_ACT_CNT_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DP
*/
#define FIO_DSL_PMI_DP_ACT_CNT_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DP,  0x05, struct dsl_pmi_ioctl_dp_activation_cnt_s)


/**
   Shutdown the traffic on the the datapath driver.

\remarks
   Therefore the datapath driver must be up and running (run state) and must support
   the access functions.

\param dp_activation_cnt Pointer to \ref dsl_pmi_ioctl_dp_traffic_ctrl_s.

\code
   struct dsl_pmi_ioctl_dp_activation_cnt_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dp_traffic_ctrl_s));
   ioctl_arg.dp_pcie_devif_num = dp_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_traffic_ctrl_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DP_TRAFFIC_CTRL, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DP
*/
#define FIO_DSL_PMI_DP_TRAFFIC_CTRL \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DP,  0x06, struct dsl_pmi_ioctl_dp_traffic_ctrl_s)

/**
   Trigger an TC mode switch on Datapath driver side.
   The TC related configuration would be configured down and configured up
   again with the new TC mode (configured up to the current operation state).

\remarks
   Therefore the datapath driver must be up and running and must support the
   access functions.

\param dp_dev_cfg_state Pointer to \ref dsl_pmi_ioctl_dp_dev_cfg_state_s.

\code
   struct dsl_pmi_ioctl_dp_dev_cfg_state_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dp_dev_cfg_state_s));
   ioctl_arg.dp_pcie_devif_num = dp_pcie_devif_num;
   ioctl_arg.dp_dev_tc_mode = dp_dev_tc_mode;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_dev_cfg_state_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DP_DEV_CFG_STATE_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful, current TC mode and DP operation state
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DP
*/
#define FIO_DSL_PMI_DP_DEV_TC_MODE_SWITCH \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DP,  0x7, struct dsl_pmi_ioctl_dp_dev_cfg_state_s)

/**
   Set the fcs mode configuration for the datapath driver.

\remarks
   Therefore the datapath driver must be up and running and must support the
   access functions. Further the xDSL / G.Fast FW download must have been done
   before (device state 6)

\param dp_showtime_cfg Pointer to \ref dsl_pmi_ioctl_dp_fcs_cfg_s.

\code
   struct dsl_pmi_ioctl_dp_fcs_cfg_s ioctl_arg;

   pmios_memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dp_fcs_cfg_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_fcs_cfg_s);
   ioctl_arg.dp_dev_fcs_state = dp_dev_fcs_mode;

   retval = ioctl(dev_fd, FIO_DSL_PMI_DP_FCS_STATE_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DP
*/
#define FIO_DSL_PMI_DP_FCS_STATE_SET \
	_IOWR_PMI(DSL_PMI_IOC_TYPE_DP,  0x8, struct dsl_pmi_ioctl_dp_fcs_cfg_s)

/* IO driver commands: last command entry (dummy).
   The command indexes (numbers) must be in a incremetal and continoues order
   (no gabs are allowed). The last entry must always set to the last command
   index and is used for verification and validation.
*/
#define FIO_DSL_PMI_DP_CMD_LAST \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DP,  0x09, union dsl_pmi_ioctl_args_u)


/* --------------------------------------------------------------------------
   Operation related ioctl commands (Dynamic Rate Reporting Add-On (Datapath driver) access)
*/

/**
   Return the control state of the dynamic rate reporting add-on.

\remarks
   By now DRR Add-on is a part of the DP driver thus:
   Therefore the datapath driver must be up and running and must support
   the access functions.

\param drr_cfg_s Pointer to \ref dsl_pmi_ioctl_drr_cfg_s.

\code
   struct dsl_pmi_ioctl_drr_cfg_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drr_cfg_s));
   ioctl_arg.drr_pcie_devif_num = drr_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_cfg_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRR_CFG_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DRR
*/
#define FIO_DSL_PMI_DRR_CFG_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRR,  0x00, struct dsl_pmi_ioctl_drr_cfg_s)


/**
   Control the state of the dynamic rate reporting add-on.

\remarks
   By now DRR Add-on is a part of the DP driver thus:
   Therefore the datapath driver must be up and running and must support
   the access functions.

\param drr_cfg_s Pointer to \ref dsl_pmi_ioctl_drr_cfg_s.

\code
   struct dsl_pmi_ioctl_drr_cfg_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drr_cfg_s));
   ioctl_arg.drr_pcie_devif_num = drr_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_cfg_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRR_CFG_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DRR
*/
#define FIO_DSL_PMI_DRR_CFG_SET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRR,  0x01, struct dsl_pmi_ioctl_drr_cfg_s)


/**
   Get control the dynamic rate reporting add-on.

\remarks
   By now DRR Add-on is a part of the DP driver thus:
   Therefore the datapath driver must be up and running and must support
   the access functions.

\param drr_ctrl_s Pointer to \ref dsl_pmi_ioctl_drr_ctrl_s.

\code
   struct dsl_pmi_ioctl_drr_ctrl_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drr_ctrl_s));
   ioctl_arg.drr_pcie_devif_num = drr_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_ctrl_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRR_CTRL_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DRR
*/
#define FIO_DSL_PMI_DRR_CTRL_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRR,  0x02, struct dsl_pmi_ioctl_drr_ctrl_s)


/**
   Set control the dynamic rate reporting add-on.

\remarks
   By now DRR Add-on is a part of the DP driver thus:
   Therefore the datapath driver must be up and running and must support
   the access functions.

\param drr_ctrl_s Pointer to \ref dsl_pmi_ioctl_drr_ctrl_s.

\code
   struct dsl_pmi_ioctl_drr_ctrl_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drr_ctrl_s));
   ioctl_arg.drr_pcie_devif_num = drr_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_ctrl_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRR_CTRL_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DRR
*/
#define FIO_DSL_PMI_DRR_CTRL_SET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRR,  0x03, struct dsl_pmi_ioctl_drr_ctrl_s)


/**
   Perform read operation of Queue Fill Level

\remarks
   By now DRR Add-on is a part of the DP driver thus:
   Therefore the datapath driver must be up and running and must support
   the access functions.

\param drr_qfl_s Pointer to \ref dsl_pmi_ioctl_drr_qfl_s.

\code
   struct dsl_pmi_ioctl_drr_qfl_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drr_qfl_s));
   ioctl_arg.drr_pcie_devif_num = drr_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_qfl_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRR_QFL_READ, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DRR
*/
#define FIO_DSL_PMI_DRR_QFL_READ \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRR,  0x04, struct dsl_pmi_ioctl_drr_qfl_s)


/**
   Perform write operation of Queue Fill Level

\remarks
   By now DRR Add-on is a part of the DP driver thus:
   Therefore the datapath driver must be up and running and must support
   the access functions.

\param drr_qfl_s Pointer to \ref dsl_pmi_ioctl_drr_qfl_s.

\code
   struct dsl_pmi_ioctl_drr_qfl_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_drr_qfl_s));
   ioctl_arg.drr_pcie_devif_num = drr_pcie_devif_num;
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_qfl_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_DRR_QFL_WRITE, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_DRR
*/
#define FIO_DSL_PMI_DRR_QFL_WRITE \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRR,  0x05, struct dsl_pmi_ioctl_drr_qfl_s)


/* IO driver commands: last command entry (dummy).
   The command indexes (numbers) must be in a incremetal and continoues order
   (no gabs are allowed). The last entry must always set to the last command
   index and is used for verification and validation.
*/
#define FIO_DSL_PMI_DRR_CMD_LAST \
	_IOR_PMI(DSL_PMI_IOC_TYPE_DRR,  0x06, union dsl_pmi_ioctl_args_u)


/* --------------------------------------------------------------------------
   Operation related ioctl commands for the support of the EOC Transparent Forwarding
   Incoming EOC datagram messages are filtered out by the driver and are collected
   within an internal buffer.
*/

/**
   Release the device TFW configuration.

   The allocated setup and window buffer memory is released.

\param tfw_dev_cfg_release Pointer to \ref dsl_pmi_ioctl_tfw_dev_cfg_release_s.

\code
   struct dsl_pmi_ioctl_tfw_dev_cfg_release_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_tfw_dev_cfg_release_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_dev_cfg_release_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_TFW_DEV_CONFIG_RELEASE, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_EOC_TFW
*/
#define FIO_DSL_PMI_TFW_DEV_CONFIG_RELEASE \
	_IOW_PMI(DSL_PMI_IOC_TYPE_TFW,  0x00, struct dsl_pmi_ioctl_tfw_dev_cfg_release_s)

/**
   Setup the device TFW configuration.

   Therefore the required memory is allocated to setup a TFW buffer.

\remarks
   To reconfigure the TFW buffer size a existing configuration will be released.

\param dev_tfw_config Pointer to \ref dsl_pmi_ioctl_tfw_dev_config_s.

\code
   struct dsl_pmi_ioctl_tfw_dev_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_tfw_dev_config_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_dev_config_s);
   ioctl_arg.dsl_pmi_tfw_payl_filter_mode_e = tfw_filter_mode;
   ioctl_arg.dsl_pmi_tfw_drv_data_trans_e = tfw_drv_data_trans;
   ioctl_arg.window_size = window_size;

   retval = ioctl(dev_fd, FIO_DSL_PMI_TFW_DEV_CONFIG_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
        and the allocated buffer size is returned via ioctl_arg.tfw_buffer_size.
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_EOC_TFW
*/
#define FIO_DSL_PMI_TFW_DEV_CONFIG_SET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_TFW,  0x01, struct dsl_pmi_ioctl_tfw_dev_config_s)


/**
   Returns the device TFW settings.

\param tfw_config Pointer to \ref dsl_pmi_ioctl_tfw_dev_config_s.

\code
   struct dsl_pmi_ioctl_tfw_dev_config_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_tfw_dev_config_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_dev_config_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_TFW_DEV_CONFIG_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_EOC_TFW
*/
#define FIO_DSL_PMI_TFW_DEV_CONFIG_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_TFW, 0x02, struct dsl_pmi_ioctl_tfw_dev_config_s)

/**
   Returns the TFW status.

\param tfw_config Pointer to \ref dsl_pmi_ioctl_tfw_status_s.

\code
   struct dsl_pmi_ioctl_tfw_status_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_tfw_status_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_status_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_TFW_STATUS_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_EOC_TFW
*/
#define FIO_DSL_PMI_TFW_STATUS_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_TFW, 0x03, struct dsl_pmi_ioctl_tfw_status_s)

/**
   Reset the TFW setup.
   Reset the window buffer and statistics (on demand)

\param tfw_dev_reset Pointer to \ref dsl_pmi_ioctl_tfw_reset_s.

\code
   struct dsl_pmi_ioctl_tfw_reset_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_tfw_reset_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_reset_s);
   ioctl_arg.rst_ctrl = rst_ctrl;

   retval = ioctl(dev_fd, FIO_DSL_PMI_TFW_RESET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_EOC_TFW
*/
#define FIO_DSL_PMI_TFW_RESET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_TFW,  0x04, struct dsl_pmi_ioctl_tfw_reset_s)


/**
   Activate / deactivate the image transfere.
   If the EOC TFW image transfer is activated dedicated PMI driver settings are
   changed to improve the performance (polling thread cycle time, sleep time)
   The activate / deactivate does the optimized setup or restores the driver default values.

\param tfw_drv_data_trans Pointer to \ref dsl_pmi_ioctl_tfw_drv_data_trans_s.

\code
   struct dsl_pmi_ioctl_tfw_drv_data_trans_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_tfw_drv_data_trans_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_drv_data_trans_s);
   ioctl_arg.e_drv_data_trans = e_drv_data_trans;

   retval = ioctl(dev_fd, FIO_DSL_PMI_TFW_DRV_DATA_TRANS_SET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_EOC_TFW
*/
#define FIO_DSL_PMI_TFW_DRV_DATA_TRANS_SET \
	_IOW_PMI(DSL_PMI_IOC_TYPE_TFW,  0x05, struct dsl_pmi_ioctl_tfw_drv_data_trans_s)


/**
   Read out the TFW buffer.
   This icotl allows to read out the received and accumulated EOC TFW datagram data
   out from the internal window buffer.
   Therefore a return buffer must be provided and to control the read (blocking, non-blocking)
   a timeout value can be set.

\remarks
   The provided buffer must have a size at least of the internal used section size
   (datagram size + protocol overhead, see FIO_DSL_PMI_TFW_DEV_CONFIG_GET which returns
   the allocated TFW buffer and section size)

\param tfw_user_data_get Pointer to \ref dsl_pmi_ioctl_tfw_user_data_get_s.

\code
   struct dsl_pmi_ioctl_tfw_user_data_get_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_tfw_user_data_get_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_user_data_get_s);
   ioctl_arg.get_cntrl = get_cntrl;
   ioctl_arg.timeout_ms = timeout_ms;
   ioctl_arg.buf_size = buf_size;
   ioctl_arg.p_data_buf = p_data_buf;

   retval = ioctl(dev_fd, FIO_DSL_PMI_TFW_USER_DATA_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

   The ioctl call updates the corresponding return values:
   - get_cntrl: returns the result of the call (complete, fail reason, read status)
   - buf_size: returns the total size of all returned messages.

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_EOC_TFW
*/
#define FIO_DSL_PMI_TFW_USER_DATA_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_TFW, 0x06, struct dsl_pmi_ioctl_tfw_user_data_get_s)


/**
   Returns the device TFW statistics.

\remarks
   Depends on the driver compilation options (for more details, refer to drv_dsl_pmi_config.h)

\param tfw_statistic Pointer to \ref dsl_pmi_ioctl_tfw_statistic_s.

\code
   struct dsl_pmi_ioctl_dbst_dev_statistic_s ioctl_arg;

   memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_tfw_statistic_s));
   ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_statistic_s);

   retval = ioctl(dev_fd, FIO_DSL_PMI_TFW_STATISTIC_GET, (DSL_PMI_IOCTL_ARG)&ioctl_arg) ;
\endcode

\return Return value as follows:
   - 0: if successful
   - An error code in case of error

\remarks
   A return code is set within the struct member cntrl (see \ref dsl_pmi_ioctl_cntrl_s).
   The error code is described in drv_dsl_pmi_error.h.

\ingroup DRV_PMI_EOC_TFW
*/
#define FIO_DSL_PMI_TFW_STATISTIC_GET \
	_IOR_PMI(DSL_PMI_IOC_TYPE_TFW, 0x07, struct dsl_pmi_ioctl_tfw_statistic_s)


/* IO driver commands: last command entry (dummy).
   The command indexes (numbers) must be in a incremetal and continoues order
   (no gabs are allowed). The last entry must always set to the last command
   index and is used for verification and validation.
*/
#define FIO_DSL_PMI_TFW_CMD_LAST \
	_IOR_PMI(DSL_PMI_IOC_TYPE_TFW,  0x08, union dsl_pmi_ioctl_args_u)


/* ----------------------------------------------------------------------------
   Provides the last entries of the ioctl command groups.

   The values are generated by the preprocessor while compile time, and they
   are used for an version check while startup.
*/
/** Last entry of the "HW access" command list */
#define DSL_PMI_IOCTL_DRV_CMD_LAST_ENTRY  FIO_DSL_PMI_DRV_CMD_LAST_E
/** Last entry of the "HW access" command list */
#define DSL_PMI_IOCTL_DEV_CMD_LAST_ENTRY  FIO_DSL_PMI_DEV_CMD_LAST_E
/** Last entry of the "operation" command list */
#define DSL_PMI_IOCTL_OP_CMD_LAST_ENTRY  FIO_DSL_PMI_OP_CMD_LAST_E
/** Last entry of the "datapath" command list */
#define DSL_PMI_IOCTL_DP_CMD_LAST_ENTRY  FIO_DSL_PMI_DP_CMD_LAST_E
/** Last entry of the "drr" command list */
#define DSL_PMI_IOCTL_DRR_CMD_LAST_ENTRY  FIO_DSL_PMI_DRR_CMD_LAST_E
/** Last entry of the "TFW" command list */
#define DSL_PMI_IOCTL_TFW_CMD_LAST_ENTRY  FIO_DSL_PMI_TFW_CMD_LAST_E


/* === internal use (for internal use) ========================================
   IOCTL Interface - control setup for ioctl access (do not touch)
*/

#ifdef GET_FIELD_3
#	undef GET_FIELD_3
#endif

#ifdef SEPARATOR
#	undef SEPARATOR
#endif

#ifdef NO_SEPARATOR
#	undef NO_SEPARATOR
#endif

/*
   Collect the available ioctls of type "Driver Access" (DSL_PMI_IOC_TYPE_DRV).
   Out of this list we generate the required checks and function table for
   this ioctl type.
*/
#define DSL_PMI_IOCTL_INTERFACE_DRIVER_CMDS \
	GET_FIELD_3(FIO_DSL_PMI_DRV_VERSION_GET,  struct dsl_pmi_ioctl_drv_version_s, "Returns the version information", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DRV_RETCODE_GET,  struct dsl_pmi_ioctl_drv_retcode_s, "Returns the error/return code string", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_PCIE_IF_DATA_SET, struct dsl_pmi_ioctl_pcie_if_data_set_s, "Sets the PCIe IF data", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_PCIE_IF_DATA_GET, struct dsl_pmi_ioctl_pcie_if_data_get_s, "Returns the PCIe IF data", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DRV_CONFIG_SET,   struct dsl_pmi_ioctl_drv_config_set_s, "Sets the driver configuration", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DRV_CONFIG_GET,   struct dsl_pmi_ioctl_drv_config_get_s, "Returns the driver configuration", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DRV_DEBUGLEVEL_SET,   struct dsl_pmi_ioctl_drv_dbg_level_s, "Sets the level of debug outputs", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DRV_DEBUGLEVEL_GET,   struct dsl_pmi_ioctl_drv_dbg_level_s, "Returns the level of debug outputs", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DEV_CONFIG_SET,   struct dsl_pmi_ioctl_dev_config_s, "Sets the device settings per device (MEI Mode)", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DEV_CONFIG_GET,   struct dsl_pmi_ioctl_dev_config_s, "Returns the device settings per device (MEI Mode)", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DEV_CONTROL_SET,  struct dsl_pmi_ioctl_dev_control_s, "Sets the device control settings per device", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DEV_CONTROL_GET,  struct dsl_pmi_ioctl_dev_control_s, "Returns the device control settings per device", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DEV_STATUS_GET,   struct dsl_pmi_ioctl_dev_status_s, "Returns the drv device status", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DEV_AUTOMSG_CTRL_SET, struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s, "Sets the settings for auto msg handling", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_AUTOMSG_CTRL_GET, struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s, "Returns the settings for auto msg handling", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_GLB_CONFIG,       struct dsl_pmi_ioctl_glb_config_s, "Set/Get global driver settings (for debugging)", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DEV_WARMSTART,    struct dsl_pmi_ioctl_dev_warmstart_s, "Trigger a device warmstart", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_ICB_CFG_SET,    struct dsl_pmi_ioctl_icb_config_s, "Setup the ICB link config", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_ICB_CFG_GET,    struct dsl_pmi_ioctl_icb_config_s, "Return the ICB link config", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_PSS_STATUS_GET, struct dsl_pmi_ioctl_pss_status_s, "Return the PSS Status", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DEV_INST_STATUS_GET, struct dsl_pmi_ioctl_dev_inst_status_s, "Return the device instance Status", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DEV_CONFIG_RESET, struct dsl_pmi_ioctl_cntrl_s, "Reset device configuration", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_ICB_STATUS_GET,   struct dsl_pmi_ioctl_icb_status_s, "Return the ICB Status", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DRV_CMD_LAST,     struct dsl_pmi_ioctl_cntrl_s, "Last driver ioctl cmd", NO_SEPARATOR)

/*
   Collect the available ioctls of type "HW Access" (DSL_PMI_IOC_TYPE_DEV).
   Out of this list we generate the required checks and function table for
   this ioctl type.
*/
#define DSL_PMI_IOCTL_INTERFACE_DEV_CMDS \
	GET_FIELD_3(FIO_DSL_PMI_DEV_STATISTIC_GET,  struct dsl_pmi_ioctl_dev_statistic_s, "Returns the driver and interface statistics", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_REG_SET,  struct dsl_pmi_ioctl_dev_reg_s, "Write to a MEI register", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_REG_GET,  struct dsl_pmi_ioctl_dev_reg_s, "Read from a MEI register", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_MDIDBG_WRITE,  struct dsl_pmi_ioctl_dev_mdi_dbg_s, "Write to the device via MDI Debug.", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_MDIDBG_READ,  struct dsl_pmi_ioctl_dev_mdi_dbg_s, "Read from the device via MDI Debug.", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_MEM_WRITE,  struct dsl_pmi_ioctl_dev_mem_access_s, "Write to the device mem via PCI", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_MEM_READ,  struct dsl_pmi_ioctl_dev_mem_access_s, "Read from the device mem via PCI", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_RESET,  struct dsl_pmi_ioctl_dev_reset_s, "Do a reset of the devices on device level", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_FW_DOWNLOAD,  struct dsl_pmi_ioctl_dev_fw_download_s, "Do a FW download to the DSL PMI device.", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_TEST_CNTRL,  struct dsl_pmi_ioctl_dev_test_control_s, "Performs range and built-in tests", SEPARATOR) \
	GET_FIELD_3(FIO_DSL_PMI_DEV_MEM_WRITE_IO32,  struct dsl_pmi_ioctl_dev_mem_access_s, "Write to the device mem via PCI (IO32 Access)", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_MEM_READ_IO32,  struct dsl_pmi_ioctl_dev_mem_access_s, "Read from the device mem via PCI (IO32 Access)", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DBST_CFG_RELEASE,  struct dsl_pmi_ioctl_dbst_cfg_release_s, "Release Debug Stream configuration", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DBST_CFG_RESET,  struct dsl_pmi_ioctl_dbst_dev_reset_s, "Reset the Debug Stream data (FIFO, stat)", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DBST_DEV_CONFIG_SET,  struct dsl_pmi_ioctl_dbst_dev_config_s, "Setup the Device Debug Stream configuration", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DBST_DEV_CONFIG_GET,  struct dsl_pmi_ioctl_dbst_dev_config_s, "Returns the Device Debug Stream configuration", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DBST_DEV_START,  struct dsl_pmi_ioctl_dbst_start_stop_s, "Start the Device Debug Streams", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DBST_DEV_STOP,  struct dsl_pmi_ioctl_dbst_start_stop_s, "Stop the Device Debug Streams", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DBST_USER_DATA_GET,  struct dsl_pmi_ioctl_dbst_user_data_get_s, "Read out the debug stream data", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DBST_FW_CONFIG_SET,  struct dsl_pmi_ioctl_dbst_fw_config_s, "Setup the FW Debug Stream configuration", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DBST_FW_CONFIG_GET,  struct dsl_pmi_ioctl_dbst_fw_config_s, "Returns the FW Debug Stream configuration", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DBST_DEV_STATISTIC_GET,  struct dsl_pmi_ioctl_dbst_dev_statistic_s, "Returns the Debug Stream statistics", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_EVT_INS_CREATE,  struct dsl_pmi_ioctl_evt_ins_create_s, "Create event insert from user input", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_EVT_INS_START, struct dsl_pmi_ioctl_evt_ins_start_stop_s, "Start device event insert", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_EVT_INS_STOP, struct dsl_pmi_ioctl_evt_ins_start_stop_s, "Stop device event insert", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_EVT_INS_PAUSE, struct dsl_pmi_ioctl_evt_ins_pause_resume_s, "Pause device event insert", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_EVT_INS_RESUME, struct dsl_pmi_ioctl_evt_ins_pause_resume_s, "Resume event insert", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_EVT_INS_RELEASE, struct dsl_pmi_ioctl_evt_ins_release_s, "Release event insert data", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_EVT_STATUS_GET, struct dsl_pmi_ioctl_dev_evt_status_s, "Return the event status", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_POWER_DOWN, struct dsl_pmi_ioctl_dev_power_down_s, "Do a power down of the devices", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_FW_DBG_BUF_SETUP, struct dsl_pmi_ioctl_dev_fw_dbg_buf_s, "Setup Debug Buffer for FW", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_FW_DBG_BUF_RELEASE, struct dsl_pmi_ioctl_dev_fw_dbg_buf_s, "Release FW Debug Buffer", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_FW_DBG_BUF_AVAILABILITY_SET, struct dsl_pmi_ioctl_dev_fw_dbg_buf_s, "Enable/Disable FW Debug Buffer", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_FW_DBG_BUF_STATUS_GET, struct dsl_pmi_ioctl_dev_fw_dbg_buf_s, "Get status information of FW Debug Buffer", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_FW_FLASH_UPDATE,  struct dsl_pmi_ioctl_dev_fw_flash_update_s, "Do a FW download with FLASH boot mode.", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_FLASH_MEM_READ,  struct dsl_pmi_ioctl_dev_mem_access_s, "Read from the device FLASH mem via SPI", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_THERMALZONE_TEMP_GET,  struct dsl_pmi_ioctl_dev_thermalzone_temp_s, "Read the actual thermal zone temperature", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DEV_CMD_LAST,  struct dsl_pmi_ioctl_cntrl_s, "Last HW ioctl cmd", NO_SEPARATOR)

/*
   Collect the available ioctls of type "Operation" (DSL_PMI_IOC_TYPE_OP)
*/

#define DSL_PMI_IOCTL_INTERFACE_FW_CMDS \
	GET_FIELD_3(FIO_DSL_PMI_OP_MSG_SEND,  struct dsl_pmi_ioctl_dev_message_send_s, "Send message and wait for ACK", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_OP_CMDMSG_WRITE,  struct dsl_pmi_ioctl_dev_message_s, "Write message", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_OP_ACKMSG_READ,  struct dsl_pmi_ioctl_dev_message_s, "Check for and read ACK message.", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_OP_AUTOMSG_READ,  struct dsl_pmi_ioctl_dev_message_s, "Check for and read a autonomous message.", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_OP_CMD_LAST,  struct dsl_pmi_ioctl_cntrl_s, "Last FW ioctl cmd", NO_SEPARATOR)

/*
   Collect the available ioctls of type "Operation" (DSL_PMI_IOC_TYPE_OP)
*/
#define DSL_PMI_IOCTL_INTERFACE_DP_CMDS \
	GET_FIELD_3(FIO_DSL_PMI_DP_DEV_CFG_STATE_GET,  struct dsl_pmi_ioctl_dp_dev_cfg_state_s, "Set datapath driver cfg state", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DP_DEV_CFG_STATE_SET,  struct dsl_pmi_ioctl_dp_dev_cfg_state_s, "Get datapath driver cfg state", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DP_SHOWTIME_STATE_GET,  struct dsl_pmi_ioctl_dp_showtime_cfg_s, "Set line showtime cfg", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DP_SHOWTIME_STATE_SET,  struct dsl_pmi_ioctl_dp_showtime_cfg_s, "Get line showtime cfg", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DP_HD_CNT_GET,  struct dsl_pmi_ioctl_dp_host_desc_cnt_s,  "Get host descriptor counter", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DP_ACT_CNT_GET, struct dsl_pmi_ioctl_dp_activation_cnt_s, "Get activation counter", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DP_TRAFFIC_CTRL, struct dsl_pmi_ioctl_dp_traffic_ctrl_s, "Control the datapath traffic", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DP_DEV_TC_MODE_SWITCH, struct dsl_pmi_ioctl_dp_dev_cfg_state_s, "Switch the TC mode", SEPARATOR)\
    GET_FIELD_3(FIO_DSL_PMI_DP_FCS_STATE_SET, struct dsl_pmi_ioctl_dp_fcs_cfg_s, "Set datapath FCS mode", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DP_CMD_LAST,  struct dsl_pmi_ioctl_cntrl_s, "Last DP ioctl cmd", NO_SEPARATOR)

/*
   Collect the available ioctls of type "DRR" (DSL_PMI_IOC_TYPE_DRR)
*/
#define DSL_PMI_IOCTL_INTERFACE_DRR_CMDS \
	GET_FIELD_3(FIO_DSL_PMI_DRR_CFG_GET,  struct dsl_pmi_ioctl_drr_cfg_s, "Get DRR configuration", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DRR_CFG_SET,  struct dsl_pmi_ioctl_drr_cfg_s, "Configure DRR", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DRR_CTRL_GET,  struct dsl_pmi_ioctl_drr_ctrl_s, "Get DRR control", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DRR_CTRL_SET,  struct dsl_pmi_ioctl_drr_ctrl_s, "Control DRR", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DRR_QFL_READ,  struct dsl_pmi_ioctl_drr_qfl_s, "Read Queue Fill Level", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DRR_QFL_WRITE,  struct dsl_pmi_ioctl_drr_qfl_s, "Write Queue Fill Level", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_DRR_CMD_LAST,  struct dsl_pmi_ioctl_cntrl_s, "Last DRR ioctl cmd", NO_SEPARATOR)

/*
   Collect the available ioctls of type "TFW" (DSL_PMI_IOC_TYPE_TFW)
*/
#define DSL_PMI_IOCTL_INTERFACE_TFW_CMDS \
	GET_FIELD_3(FIO_DSL_PMI_TFW_DEV_CONFIG_RELEASE,  struct dsl_pmi_ioctl_tfw_dev_cfg_release_s, "Release the TFW config", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_TFW_DEV_CONFIG_SET,  struct dsl_pmi_ioctl_tfw_dev_config_s, "Set the TFW config", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_TFW_DEV_CONFIG_GET,  struct dsl_pmi_ioctl_tfw_dev_config_s, "Get the TFW config", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_TFW_STATUS_GET,  struct dsl_pmi_ioctl_tfw_status_s, "Get the TFW Status", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_TFW_RESET,  struct dsl_pmi_ioctl_tfw_reset_s, "Reset the TFW config", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_TFW_DRV_DATA_TRANS_SET,  struct dsl_pmi_ioctl_tfw_drv_data_trans_s, "Activate/deactivae the drv cfg for data transfer", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_TFW_USER_DATA_GET,  struct dsl_pmi_ioctl_tfw_user_data_get_s, "Read out the TFW data", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_TFW_STATISTIC_GET,  struct dsl_pmi_ioctl_tfw_statistic_s, "Returns the TFW statistics", SEPARATOR)\
	GET_FIELD_3(FIO_DSL_PMI_TFW_CMD_LAST,  struct dsl_pmi_ioctl_cntrl_s, "Last TFW ioctl cmd", NO_SEPARATOR)

/* Setup for enum */
#define GET_FIELD_3(FIO_CMD, ARG_TYPE, CMD_DESCR, sep) FIO_CMD##_E sep
#define SEPARATOR  ,
#define NO_SEPARATOR

/** Enumeration over all "Driver Access" ioctl commands */
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_DRIVER_CMDS
} DSL_PMI_IOCTL_DRV_CMDS_E;

/** Enumeration over all "DEV Access" ioctl commands */
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_DEV_CMDS
} DSL_PMI_IOCTL_DEV_CMDS_E;

/** Enumeration over all "FW Access" ioctl commands */
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_FW_CMDS
} DSL_PMI_IOCTL_OP_CMDS_E;


/** Enumeration over all "Datapath Access" ioctl commands */
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_DP_CMDS
} DSL_PMI_IOCTL_DP_CMDS_E;

/** Enumeration over all "Dynamic Rate Reporting (Datapath) Access" ioctl commands */
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_DRR_CMDS
} DSL_PMI_IOCTL_DRR_CMDS_E;

/** Enumeration over all "Transparent Forwarding" ioctl commands */
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_TFW_CMDS
} DSL_PMI_IOCTL_TFW_CMDS_E;


#undef GET_FIELD_3
#undef SEPARATOR
#undef NO_SEPARATOR


#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_INTERFACE_H */

