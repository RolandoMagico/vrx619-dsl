/******************************************************************************

         Copyright (c) 2016 - 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/
#ifndef HMH_HOST_MESSAGES_H
#define HMH_HOST_MESSAGES_H

#include "lib_dsl_orion_msg_hmh_host_messages_defines.h"
#include "lib_dsl_orion_msg_cnth_host_messages_defines.h"
#include "lib_dsl_orion_msg_ipd_host_messages_defines.h"

/*===================== Temporary #defines start=========================================*/
#define NOT_DEFINED_YET 0
#define CMD_Frac_INP_US_Set  NOT_DEFINED_YET     /* GMX name:  CMD_Set_FracINP_US        */
/*===================== Temporary #defines end  =========================================*/

/*================ FW defaults temporarily changed by FW to development defaults ========*/
/* CMD_Counter_Configure: TR1 Enabled changed to Disabled                                */
/* CMD_Modem_FSM_Options_Set: HMH_8904_AUTORESTART_MASK, Autorestart changed to Disabled */
/* CMD_Modem_FSM_Options_Set: HMH_8904_FAST_RETRAIN_MASK, Fast Retrain changed to Disabled */
/*=======================================================================================*/



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_HYBRID_LINEDRIVER_SETUP_      CMD_Hybrid_Linedriver_Setup
 *  @{
 */

/** Message ID for CMD_Hybrid_Linedriver_Setup.  */
#define HMH_CMD_HYBRID_LINEDRIVER_SETUP 0x8101u

/** Message properties for CMD_Hybrid_Linedriver_Setup.  */
#define HMH_CMD_HYBRID_LINEDRIVER_SETUP_EXTEND (HMH_CMD_HYBRID_LINEDRIVER_SETUP | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_HW_CONFIG)


/** Basic hybrid and line driver setup.
Based on this configuration the FW performs line-driver related configurations like
choosing the appropriate line-driver control interface, enabling peak prediction etc.
*/
typedef struct
{
    /** Structure with Hybrid and linedriver settings.  */
    T_HMH_HybridLdSetup tHybridLdSetup;
} T_HMH_CmdHybridLinedriverSetup;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_HYBRID_LINEDRIVER_SETUP_  ACK_Hybrid_Linedriver_Setup
 *  @{
 */

/** Message ID for ACK_Hybrid_Linedriver_Setup.  */
#define HMH_ACK_HYBRID_LINEDRIVER_SETUP 0x8101u

/** @} */

/*===========================================================================*/
/*===================== Command border ======================================*/
/*===========================================================================*/

/** @addtogroup _MSG_CMD_HYBRID_LINEDRIVER_SETUP_GET_ CMD_Hybrid_Linedriver_Setup_Get
 *  @{
 */

/** Message ID for CMD_Hybrid_Linedriver_Setup_Get.  */
#define HMH_CMD_HYBRID_LINEDRIVER_SETUP_GET 0x0101u

/** Message properties for CMD_Hybrid_Linedriver_Setup_Get.  */
#define HMH_CMD_HYBRID_LINEDRIVER_SETUP_GET_EXTEND (HMH_CMD_HYBRID_LINEDRIVER_SETUP_GET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Readback message for parameters configured with @ref _MSG_CMD_HYBRID_LINEDRIVER_SETUP_. */
typedef struct
{
   /** Number of bytes to be read. */
   T_HMH_ParaU16 NumRead;
} T_HMH_CmdHybridLinedriverSetupGet;

/** @} */

/*===========================================================================*/
/*===================== Command border ======================================*/
/*===========================================================================*/
/** @addtogroup _MSG_ACK_HYBRID_LINEDRIVER_SETUP_GET_ ACK_Hybrid_Linedriver_Setup_Get
 *  @{
 */

/** Message ID for ACK_Hybrid_Linedriver_Setup_Get.  */
#define HMH_ACK_HYBRID_LINEDRIVER_SETUP_GET 0x0101u

/** Provides the used hybrid and linedriver settings. */
typedef struct
{
    /** Configured Hybrid and linedriver settings.  */
    T_HMH_HybridLdSetup tHybridLdSetup;
} T_HMH_AckHybridLinedriverSetupGet;

/** @} */

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_HW_CONFIG_SET_ CMD_HW_Config_Set
 *  @{
 */

/** Message ID for CMD_HW_Config_Set.  */
#define HMH_CMD_HW_CONFIG_SET 0x8102u

/** Message properties for CMD_HW_Config_Set.  */
#define HMH_CMD_HW_CONFIG_SET_EXTEND (HMH_CMD_HW_CONFIG_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_HW_CONFIG)

/** DirectLdoSupply: 1.15 V.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE */
#define HMH_8102_DIRECT_LDO_SUPPLY_2_MASK 0x0002u
/** Bit offset of HMH_8102_DIRECT_LDO_SUPPLY_2_MASK   */
#define HMH_8102_DIRECT_LDO_SUPPLY_2_POS 1

/** DirectLdoSupply: 2.6 V.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE */
#define HMH_8102_DIRECT_LDO_SUPPLY_1_MASK 0x0001u
/** Bit offset of HMH_8102_DIRECT_LDO_SUPPLY_1_MASK   */
#define HMH_8102_DIRECT_LDO_SUPPLY_1_POS 0

/** XoClockConfig: XO Clock Selection (CO-only).
    Selection between oscillator clocks 35.328 or 36 MHz.
    - 0B: 36.00  MHz
    - 1B: 35.328 MHz
    - Default Value: 0
*/
#define HMH_8102_XO_CLK_SELECT_MASK 0x0002u
/** XoClockConfig: Bit offset of HMH_8102_XO_CLK_SELECT_MASK   */
#define HMH_8102_XO_CLK_SELECT_POS 1
/** XoClockConfig: XO ClockOut Configuration.
    For Pads CLKOUT_P/CLKOUT_N. If enabled, oscillator (35.328/36MHz) clock is available
    at diffential output for 2nd device (e.g. Bonding application).
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE */
#define HMH_8102_XO_CLK_OUT_MASK 0x0001u
/** XoClockConfig: Bit offset of HMH_8102_XO_CLK_OUT_MASK   */
#define HMH_8102_XO_CLK_OUT_POS 0



/** The message configures specific board level related hardware settings
    (like certain clock outputs).
 */
typedef struct
{
    /** Direct LDO Supply.
    Bitmap, description starting at @ref HMH_8102_DIRECT_LDO_SUPPLY_2_MASK.

    @note
    If board design supplies 2.6V and/or 1.15V directly then on-chip LDOs are
    not required and will remain off.
    */
    T_HMH_ParaU16 DirectLdoSupply;
    /** XO Clock Configuration.
    Bitmap, description starting at @ref HMH_8102_XO_CLK_SELECT_MASK.
    */
    T_HMH_ParaU16 XoClockConfig;
    /** CLKIN2 Clock Input Selection.
    Valid Values:
    - 0: 125 MHz
    - 1: 100 MHz
    - 2:  25 MHz
    - Default Value: 1

    @note
    For PCIe, only the default value of 100MHz is supported; if this parameter is
    set to a value different than the reset value of 100MHz, it is mandatory to
    follow the sequence:
    -# Disable the system interface
    -# Change the SERDES reference clock input setting
    -# Allow 10ms settling time
    -# Enable the system interface
    */
    T_HMH_ParaU16 Clkin2;
    /** Serdes Output Amplitude.
    The parameter must only be changed while the system interface has been disabled.

    - Range: tbd.
    - Default Value: tbd.
    */
    T_HMH_ParaU16 SerdesOutAmplitude;
    /** "Dying Gasp".
    If no appropriate Loss-of-Power (LPR) circuitry is part of the PCB, then
    the respective on-chip comparator must be turned off.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
    */
    T_HMH_ParaU16 DyingGasp;
    /** RGMII Power Supply.
    Selects the RGMII power supply before start-up of the RGMII interface.
    - 0: 3.3 V
    - 1: 2.5 V
    - Default Value: 0
    */
    T_HMH_ParaU16 RgmiiSupply;
} T_HMH_CmdHwConfigSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_HW_CONFIG_SET_ ACK_HW_Config_Set
 *  @{
 */

/** Message ID for ACK_HW_Config_Set.  */
#define HMH_ACK_HW_CONFIG_SET 0x8102u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_GPIO_CONFIGURE_ CMD_GPIO_Configure
 *  @{
 */

/** Message ID for CMD_GPIO_Configure.  */
#define HMH_CMD_GPIO_CONFIGURE 0x8104u

/** Message properties for CMD_GPIO_Configure.  */
#define HMH_CMD_GPIO_CONFIGURE_EXTEND (HMH_CMD_GPIO_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_HW_CONFIG)

/** GpioProp: Property Mask for Pin GPIO23 */
#define HMH_GPIO23_MASK 0x00800000u
/** GpioProp: Bit offset (position) of HMH_GPIO23_MASK. */
#define HMH_GPIO23_POS 23
/** GpioProp: Property Mask for Pin GPIO22.*/
#define HMH_GPIO22_MASK 0x00400000u
/** GpioProp: Bit offset (position) of HMH_GPIO22_MASK. */
#define HMH_GPIO22_POS 22
/** GpioProp: Property Mask for Pin GPIO21. */
#define HMH_GPIO21_MASK 0x00200000u
/** GpioProp: Bit offset (position) of HMH_GPIO21_MASK. */
#define HMH_GPIO21_POS 21
/** GpioProp: Property Mask for Pin GPIO20. */
#define HMH_GPIO20_MASK 0x00100000u
/** GpioProp: Bit offset (position) of HMH_GPIO20_MASK. */
#define HMH_GPIO20_POS 20
/** GpioProp: Property Mask for Pin GPIO19. */
#define HMH_GPIO19_MASK 0x00080000u
/** GpioProp: Bit offset (position) of HMH_GPIO19_MASK. */
#define HMH_GPIO19_POS 19
/** GpioProp: Property Mask for Pin GPIO18. */
#define HMH_GPIO18_MASK 0x00040000u
/** GpioProp: Bit offset (position) of HMH_GPIO18_MASK. */
#define HMH_GPIO018_POS 18
/** GpioProp: Property Mask for Pin GPIO17. */
#define HMH_GPIO17_MASK 0x00020000u
/** GpioProp: Bit offset (position) of HMH_GPIO17_MASK. */
#define HMH_GPIO17_POS 17
/** GpioProp: Property Mask for Pin GPIO16. */
#define HMH_GPIO16_MASK 0x00010000u
/** GpioProp: Bit offset (position) of HMH_GPIO16_MASK. */
#define HMH_GPIO16_POS 16
/** GpioProp: Property Mask for Pin GPIO15. */
#define HMH_GPIO15_MASK 0x00008000u
/** GpioProp: Bit offset (position) of HMH_GPIO15_MASK. */
#define HMH_GPIO15_POS 15
/** GpioProp: Property Mask for Pin GPIO14. */
#define HMH_GPIO14_MASK 0x00004000u
/** GpioProp: Bit offset (position) of HMH_GPIO14_MASK. */
#define HMH_GPIO14_POS 14
/** GpioProp: Property Mask for Pin GPIO13. */
#define HMH_GPIO13_MASK 0x00002000u
/** GpioProp: Bit offset (position) of HMH_GPIO13_MASK. */
#define HMH_GPIO13_POS 13
/** GpioProp: Property Mask for Pin GPIO12. */
#define HMH_GPIO12_MASK 0x00001000u
/** GpioProp: Bit offset (position) of HMH_GPIO12_MASK. */
#define HMH_GPIO12_POS 12
/** GpioProp: Property Mask for Pin GPIO11. */
#define HMH_GPIO11_MASK 0x00000800u
/** GpioProp: Bit offset (position) of HMH_GPIO11_MASK. */
#define HMH_GPIO11_POS 11
/** GpioProp: Property Mask for Pin GPIO10. */
#define HMH_GPIO10_MASK 0x00000400u
/** GpioProp: Bit offset (position) of HMH_GPIO10_MASK. */
#define HMH_GPIO10_POS 10
/** GpioProp: Property Mask for Pin GPIO9. */
#define HMH_GPIO9_MASK 0x00000200u
/** GpioProp: Bit offset (position) of HMH_GPIO9_MASK. */
#define HMH_GPIO9_POS 9
/** GpioProp: Property Mask for Pin GPIO8. */
#define HMH_GPIO8_MASK 0x00000100u
/** GpioProp: Bit offset (position) of HMH_GPIO8_MASK. */
#define HMH_GPIO8_POS 8
/** GpioProp: Property Mask for Pin GPIO7. */
#define HMH_GPIO7_MASK 0x00000080u
/** GpioProp: Bit offset (position) of HMH_GPIO7_MASK. */
#define HMH_GPIO7_POS 7
/** GpioProp: Property Mask for Pin GPIO6. */
#define HMH_GPIO6_MASK 0x00000040u
/** GpioProp: Bit offset (position) of HMH_GPIO6_MASK. */
#define HMH_GPIO6_POS 6
/** GpioProp: Property Mask for Pin GPIO5. */
#define HMH_GPIO5_MASK 0x00000020u
/** GpioProp: Bit offset (position) of HMH_GPIO5_MASK. */
#define HMH_GPIO5_POS 5
/** GpioProp: Property Mask for Pin GPIO4. */
#define HMH_GPIO4_MASK 0x00000010u
/** GpioProp: Bit offset (position) of HMH_GPIO4_MASK. */
#define HMH_GPIO4_POS 4
/** GpioProp: Property Mask for Pin GPIO3. */
#define HMH_GPIO3_MASK 0x00000008u
/** GpioProp: Bit offset (position) of HMH_GPIO3_MASK. */
#define HMH_GPIO3_POS 3
/** GpioProp: Property Mask for Pin GPIO2. */
#define HMH_GPIO2_MASK 0x00000004u
/** GpioProp: Bit offset (position) of HMH_GPIO2_MASK. */
#define HMH_GPIO2_POS 2
/** GpioProp: Property Mask for Pin GPIO1. */
#define HMH_GPIO1_MASK 0x00000002u
/** GpioProp: Bit offset (position) of HMH_GPIO1_MASK. */
#define HMH_GPIO1_POS 1
/** GpioProp: Property Mask for Pin GPIO0. */
#define HMH_GPIO0_MASK 0x00000001u
/** GpioProp: Bit offset (position) of HMH_GPIO0_MASK. */
#define HMH_GPIO0_POS 0


/** GpioProp2: 2-Bit Property Mask for Pin GPIO23 */
#define HMH_8104_GPIO23_2B_MASK 0x0000C000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO23_2B_MASK. */
#define HMH_8104_GPIO23_2B_POS 14
/** GpioProp2: 2-Bit Property Mask for Pin GIO22.*/
#define HMH_8104_GPIO22_2B_MASK 0x00003000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO22_2B_MASK. */
#define HMH_8104_GPIO22_2B_POS 12
/** GpioProp2: 2-Bit Property Mask for Pin GIO21. */
#define HMH_8104_GPIO21_2B_MASK 0x00000C00u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO21_2B_MASK. */
#define HMH_8104_GPIO21_2B_POS 10
/** GpioProp2: 2-Bit Property Mask for Pin GIO20. */
#define HMH_8104_GPIO20_2B_MASK 0x00000300u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO20_2B_MASK. */
#define HMH_8104_GPIO20_2B_POS 8
/** GpioProp2: 2-Bit Property Mask for Pin GIO19. */
#define HMH_8104_GPIO19_2B_MASK 0x000000C0u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO19_2B_MASK. */
#define HMH_8104_GPIO19_2B_POS 6
/** GpioProp2: 2-Bit Property Mask for Pin GIO18. */
#define HMH_8104_GPIO18_2B_MASK 0x00000030u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO18_2B_MASK. */
#define HMH_8104_GPIO018_2B_POS
/** GpioProp2: 2-Bit Property Mask for Pin GIO17. */
#define HMH_8104_GPIO17_2B_MASK 0x0000000Cu
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO17_2B_MASK. */
#define HMH_8104_GPIO17_2B_POS 2
/** GpioProp2: 2-Bit Property Mask for Pin GIO16. */
#define HMH_8104_GPIO16_2B_MASK 0x00000003u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO16_2B_MASK. */
#define HMH_8104_GPIO16_2B_POS 0

/** GpioProp2: 2-Bit Property Mask for Pin GPIO15. */
#define HMH_8104_GPIO15_2B_MASK 0xC0000000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO15_2B_MASK. */
#define HMH_8104_GPIO15_2B_POS 30
/** GpioProp2: 2-Bit Property Mask for Pin GPIO14. */
#define HMH_8104_GPIO14_2B_MASK 0x30000000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO14_2B_MASK. */
#define HMH_8104_GPIO14_2B_POS 28
/** GpioProp2: 2-Bit Property Mask for Pin GPIO13. */
#define HMH_8104_GPIO13_2B_MASK 0x0C000000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO13_2B_MASK. */
#define HMH_8104_GPIO13_2B_POS 26
/** GpioProp2: 2-Bit Property Mask for Pin GPIO12. */
#define HMH_8104_GPIO12_2B_MASK 0x0300000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO12_2B_MASK. */
#define HMH_8104_GPIO12_2B_POS 24
/** GpioProp2: 2-Bit Property Mask for Pin GPIO11. */
#define HMH_8104_GPIO11_2B_MASK 0x00C00000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO11_2B_MASK. */
#define HMH_8104_GPIO11_2B_POS 22
/** GpioProp2: 2-Bit Property Mask for Pin GPIO10. */
#define HMH_8104_GPIO10_2B_MASK 0x00300000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO10_2B_MASK. */
#define HMH_8104_GPIO10_2B_POS 20
/** GpioProp2: 2-Bit Property Mask for Pin GPIO9. */
#define HMH_8104_GPIO9_2B_MASK 0x000C0000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO9_2B_MASK. */
#define HMH_8104_GPIO9_2B_POS 18
/** GpioProp2: 2-Bit Property Mask for Pin GPIO8. */
#define HMH_8104_GPIO8_2B_MASK 0x00030000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO8_2B_MASK. */
#define HMH_8104_GPIO8_2B_POS 16
/** GpioProp2: 2-Bit Property Mask for Pin GPIO7. */
#define HMH_8104_GPIO7_2B_MASK 0x0000C000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO7_2B_MASK. */
#define HMH_8104_GPIO7_2B_POS 14
/** GpioProp2: 2-Bit Property Mask for Pin GPIO6. */
#define HMH_8104_GPIO6_2B_MASK 0x00003000u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO6_2B_MASK. */
#define HMH_8104_GPIO6_2B_POS 12
/** GpioProp2: 2-Bit Property Mask for Pin GPIO5. */
#define HMH_8104_GPIO5_2B_MASK 0x00000C00u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO5_2B_MASK. */
#define HMH_8104_GPIO5_2B_POS 10
/** GpioProp2: 2-Bit Property Mask for Pin GPIO4. */
#define HMH_8104_GPIO4_2B_MASK 0x00000300u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO4_2B_MASK. */
#define HMH_8104_GPIO4_2B_POS 8
/** GpioProp2: 2-Bit Property Mask for Pin GPIO3. */
#define HMH_8104_GPIO3_2B_MASK 0x000000C0u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO3_2B_MASK. */
#define HMH_8104_GPIO3_2B_POS 6
/** GpioProp2: 2-Bit Property Mask for Pin GPIO2. */
#define HMH_8104_GPIO2_2B_MASK 0x00000030u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO2_2B_MASK. */
#define HMH_8104_GPIO2_2B_POS 4
/** GpioProp2: 2-Bit Property Mask for Pin GPIO1. */
#define HMH_8104_GPIO1_2B_MASK 0x0000000Cu
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO1_2B_MASK. */
#define HMH_8104_GPIO1_2B_POS 2
/** GpioProp2: 2-Bit Property Mask for Pin GPIO0. */
#define HMH_8104_GPIO0_2B_MASK 0x00000003u
/** GpioProp2: Bit offset (position) of HMH_8104_GPIO0_2B_MASK. */
#define HMH_8104_GPIO0_2B_POS 0


/** Configures the properties of GPIO pins such as drive current, slew rate, pull-up/down resistors. */
typedef struct
{
     /** GPIO Pull Up Enable.
    Pull-up Resistor Enable Pad Control in input mode for GPIO pins 0 to 23.
    Bitmap, configuring the GPIO_PUEN HW register.
    The single-bit parameter for each pin is defined as
    - 0: Pull-up disable
    - 1: Pull-up enable

    - Default Value: 00000220H
    Bitmap structure according to the property mask starting at @ref HMH_GPIO23_MASK.
    */
    T_HMH_ParaU32 GpioPullUp;
    /** GPIO Pull Down Enable.
    Pull-down Resistor Enable Pad Control in input mode for GPIO pins 0 to 23.
    Bitmap, configuring the GPIO_PDEN HW register.
    The single-bit parameter for each pin is defined as
    - 0: Pull-down disable
    - 1: Pull-down enable

    - Default Value: 00FFFDDFH
    Bitmap structure according to the property mask starting at @ref HMH_GPIO23_MASK.
    */
    T_HMH_ParaU32 GpioPullDown;
    /** GPIO Slew Rate.
    GPIO slew rate control in output mode for GPIO pins 0 to 23.
    Bitmap, configuring the GPIO_SRC HW register.
    The single-bit parameter for each pin is defined as
    - 0: Slow (half frequency)
    - 1: Fast

    - Default Value: 00000000H
    Bitmap structure according to the property mask starting at @ref HMH_GPIO23_MASK.
    */
    T_HMH_ParaU32 GpioSlewRate;
    /** GPIO Drive Current (0-15).
    GPIO drive current strength control in output mode for GPIO pins 0 to 15.
    Bitmap, configuring the GPIO_DCC0 HW register.
    The 2-bit parameter for each pin is defined as
    - 00B: 2mA
    - 01B: 4mA
    - 10B: 8mA
    - 11B: 12mA

    - Default Value: 00000000H
    Bitmap structure as defined starting at @ref HMH_8104_GPIO15_2B_MASK
    and ending at HMH_8104_GPIO15_2B_POS.
    */
    T_HMH_ParaU32 GpioDriveCur0To15;
    /** GPIO Drive Current (16-23).
    GPIO drive current strength control in output mode for GPIO pins 16 to 23.
    Bitmap, configuring the GPIO_DCC1 HW register.
    The 2-bit parameter for each pin is defined as
    - 00B: 2mA
    - 01B: 4mA
    - 10B: 8mA
    - 11B: 12mA

    - Default Value: 00000000H
    Bitmap structure as defined starting at @ref HMH_8104_GPIO23_2B_MASK
    and ending at @ref HMH_8104_GPIO16_2B_POS.
    */
    T_HMH_ParaU32 GpioDriveCur16To23;
    /** GPIO Open Drain Enable.
    GPIO Open Drain Enable Control in output mode for GPIO pins 0 to 23.
    Bitmap, configuring the GPIO_OD HW register.
    The single-bit parameter for each pin is defined as
    - 0: Disable (No operation)
    - 1: Enable  (Open drain)

    - Default Value: 00000000H
    Bitmap structure according to the property mask starting at  @ref HMH_GPIO23_MASK.
    */
    T_HMH_ParaU32 GpioOpenDrain;
} T_HMH_CmdGpioConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_GPIO_CONFIGURE_ ACK_GPIO_Configure
 *  @{
 */

/** Message ID for ACK_GPIO_Configure.  */
#define HMH_ACK_GPIO_CONFIGURE 0x8104u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_MODEM_FSM_OPTIONS_SET_ CMD_Modem_FSM_Options_Set
 *  @{
 */

/** Message ID for CMD_Modem_FSM_Options_Set. */
#define HMH_CMD_MODEM_FSM_OPTIONS_SET 0x8904u

/** Message properties for CMD_Modem_FSM_Options_Set. */
#define HMH_CMD_MODEM_FSM_OPTIONS_SET_EXTEND (HMH_CMD_MODEM_FSM_OPTIONS_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE | PROP_SHOWTIME)

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Parameter0: Fast Retrain (G.Fast only).
    If enabled, a "fast retrain" (no new handshake) is done under the
    conditions defined for it in G.9701. If disabled, always a full
    retrain (including new handshake) is done.
    - Default Value: @ref VNX_ENABLE

    @note
    "Fast retrain" is a mandatory G.FAST behaviour, to be enabled for normal
    operation. May be disabled for debug/test purposes only.
*/
#define HMH_8904_FAST_RETRAIN_MASK 0x1000u
/** Bit offset of HMH_8904_FAST_RETRAIN_MASK   */
#define HMH_8904_FAST_RETRAIN_POS 12
/** Parameter0: L2 Semi-Auto Entry (ADSL only).
   Only effective if the L2 mode has been enabled (with Bit 8). Enables/Disables the
   automatism for semi-auto L2 entry function. It means the supervision of bandwidth
   utilization as configured by PRR_TH and L2_GUARD in CMD_ADSL_L2_BC_Configure.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8904_E11_MASK 0x0800u
/** Bit offset of HMH_8904_E11_MASK   */
#define HMH_8904_E11_POS 11
/** Parameter0: L2 Automatic Exit (ADSL only).
  Only effective if the L2 mode has been enabled (with E8). Then an automatic L2 exit
  can be enabled, based on the settings of the L2 exit criterium.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8904_E10_MASK 0x0400u
/** Bit offset of HMH_8904_E10_MASK   */
#define HMH_8904_E10_POS 10
/** Parameter0: L2 Automatic Entry (ADSL only).
  The L2 Low Power mode has to be enabled as well (with E8). In this case the
  automatic entry of the L2 mode based on threshold observation is enabled/disabled.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8904_E9_MASK 0x0200u
/** Bit offset of HMH_8904_E9_MASK   */
#define HMH_8904_E9_POS 9

/** Parameter0: L2 Mode Enable (ADSL only).
  Enables/Disables the L2 Low-Power Mode.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8904_E8_MASK 0x0100u
/** Bit offset of HMH_8904_E8_MASK   */
#define HMH_8904_E8_POS 8

/** Parameter0: GHS Bonding Exchange Only.
   Selects if the modem FSM stops after GHS Bonding exchange.

   - @ref VNX_ENABLE (=GHS bonding exchange only)
   - @ref VNX_DISABLE (The modem proceeds with the initialization until Showtime).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8904_E7_MASK 0x0080u
/** Bit offset of HMH_8904_E7_MASK   */
#define HMH_8904_E7_POS 7
/** Parameter0: L3 Grant (ADSL-CO only).
   Enables/Disables the granting of an orderly shutdown request ("L3 request")
   received from the ATU-R.
   - Default Value: @ref VNX_DISABLE

   @note
    If disabled, the ATU-C rejects an L3 request in any case. If enabled, the
   ATU-C may grant an L3 request (additional conditions must be fulfilled like
   e.g. Showtime).
*/
#define HMH_8904_E5_MASK 0x0020u
/** Bit offset of HMH_8904_E5_MASK   */
#define HMH_8904_E5_POS 5
/** Parameter0: DELT Control.
   Enable/Disable of "Loop Diagnostic Mode"
   - Default Value:  @ref VNX_DISABLE

   When enabled, the modem will go to diagnostic mode after starting link
   initialization with CMD_ModemFSM_StateSet.
*/
#define HMH_8904_E2_MASK 0x0004u
/** Bit offset of HMH_8904_E2_MASK   */
#define HMH_8904_E2_POS 2
/** Parameter0: Reserved. */
#define HMH_8904_E1_MASK 0x0002u
/** Bit offset of HMH_8904_E1_MASK   */
#define HMH_8904_E1_POS 1
/** Parameter0: Auto-Restart Control.
   Enable/Disable of "automatic restart". Automatic restart allows the modem
   state-machine to pass on to SILENT state immediately after the modem entered
   FAIL state. This happens automatically. If the automatic restart is disabled,
   the modem will stay in FAIL until explicitly set to another state by host
   command @ref _MSG_CMD_MODEM_FSM_STATE_SET_.
   
   DELT: The modem stays in DELT_COMPLETE in any case.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_8904_AUTORESTART_MASK 0x0001u
/** Bit offset of HMH_8904_AUTORESTART_MASK   */
#define HMH_8904_AUTORESTART_POS 0

/** Configuration of options for the modem state machine. */
typedef struct
{
   /** Parameter0 .
   Bitmap, description starting at @ref HMH_8904_E11_MASK*/
   T_HMH_ParaU16 Parameter0;
} T_HMH_CmdModemFsmOptionsSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_MODEM_FSM_OPTIONS_SET_ ACK_Modem_FSM_Options_Set
 *  @{
 */

/** Message ID for ACK_Modem_FSM_Options_Set. */
#define HMH_ACK_MODEM_FSM_OPTIONS_SET 0x8904u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_APS_CONTROL_SET_ CMD_APS_Control_Set
 *  @{
 */

/** Message ID for CMD_APS_Control_Set.  */
#define HMH_CMD_APS_CONTROL_SET 0x8827u

/** Message properties for CMD_APS_Control_Set.  */
#define HMH_CMD_APS_CONTROL_SET_EXTEND (HMH_CMD_APS_CONTROL_SET | PROP_VDSL | PROP_V3_X | PROP_IDLE | PROP_SHOWTIME)

/*===================================    ENA start ============================*/
/** Control_Ena: Enable-Bit for APS Event messages.
    Enables/disables the generation of autonomous Event messages (@ref _MSG_EVT_APS_LINE_STATUS_INIT_GET_).
    - 1: Enabled
    - 0: No Effect
    - Default Value: 1
*/
#define HMH_8827_APS_EVT_ENA_MASK 0x0008u
/** Bit offset of HMH_8827_APS_EVT_ENA_MASK. */
#define HMH_8827_APS_EVT_ENA_POS 3

/** Control_Ena: Enable-Bit for "Abort" as CD Check Action.
    If enabled, the action of the FW for a CD check (see below) suggesting a
    different mode than the currently used one is to enter FAIL state reporting
    a communication error (@ref E_COMM) with the specific suberror code @ref S_APS_XDSL_MODE.
    If disabled, the FW proceeds with the initialization process.
    - 1: Enabled
    - 0: No Effect
    - Default Value: 1
*/
#define HMH_8827_APS_CDCHECK_ABORT_ENA_MASK 0x0004u
/** Bit offset of HMH_8827_APS_CDCHECK_ABORT_ENA_MASK. */
#define HMH_8827_APS_CDCHECK_ABORT_ENA_POS

/** Control_Ena: Enable-Bit for CD Check.
    Enables the check for the best fitting VDSL Profile during the channel
    discovery phase.
    - 1: Enabled
    - 0: No Effect
    - Default Value: 1

   @note
   This is the check for decision point named "D2" in the APS FSM description.
*/
#define HMH_8827_APS_CDCHECK_ENA_MASK 0x0002u
/** Bit offset of HMH_8827_APS_CDCHECK_ENA_MASK. */
#define HMH_8827_APS_CDCHECK_ENA_POS 1
/** Control_Ena: Enable-Bit for APS.
    Enables the Automatic Profile Selection (APS) mode. Only if enabled, the
    other parameters of the bitmap are effective.
    - 1: Enabled
    - 0: No Effect
    - Default Value: 0
*/
#define HMH_8827_APS_ENA_MASK 0x0001u
/** Bit offset of HMH_8827_APS_ENA_MASK. */
#define HMH_8827_APS_ENA_POS 0


/*===================================    DIS start ============================*/
/** Control_Dis: Disable-Bit for APS Events messages.
    Disables the generation of autonomous Event messages (@ref _MSG_EVT_APS_LINE_STATUS_INIT_GET_).
    - 1: Disabled
    - 0: No Effect
    - Default Value: 0
*/
#define HMH_8827_APS_EVT_DIS_MASK 0x0008u
/** Bit offset of HMH_8827_APS_EVT_DIS_MASK. */
#define HMH_8827_APS_EVT_DIS_POS 3

/** Control_Dis: Disable-Bit for CD-Check Action "Abort".
    See description of @ref HMH_8827_APS_CDCHECK_ABORT_ENA_MASK.
    - 1: Disabled
    - 0: No Effect
    - Default Value: 0
*/
#define HMH_8827_APS_CDCHECK_ABORT_DIS_MASK 0x0004u
/** Bit offset of HMH_8827_APS_CDCHECK_ABORT_DIS_MASK. */
#define HMH_8827_APS_CDCHECK_ABORT_DIS_POS 2

/** Control_Dis: Disable-Bit for CD Check.
    Disables the check for the best fitting VDSL Profile during
    the channel discovery phase.
    - 1: Disabled
    - 0: No Effect
    - Default Value: 0

   @note
   This is the check for decision point named "D2" in the APS FSM description.
*/
#define HMH_8827_APS_CDCHECK_DIS_MASK 0x0002u
/** Bit offset of HMH_8827_APS_CDCHECK_DIS_MASK. */
#define HMH_8827_APS_CDCHECK_DIS_POS 1
/** Control_Dis: Disable-Bit for APS .
    Disables the Auto-Profile Selection (APS) mode. If disabled, the other
    parameters of the bitmap are not effective.
    - 1: Disabled
    - 0: No Effect
    - Default Value: 1
*/
#define HMH_8827_APS_DIS_MASK 0x0001u
/** Bit offset of HMH_8827_APS_DIS_MASK. */
#define HMH_8827_APS_DIS_POS 0



/** The message controls the behaviour of the Automatic Profile Selection mode (APS). */
typedef struct
{
   /** Control_Ena: Enable Mask.
      Bitmap, description starting at @ref HMH_8827_APS_EVT_ENA_MASK
   */
   T_HMH_ParaU16 Control_Ena;
   /** Control_Dis: Disable Mask.
      Bitmap, description starting at @ref HMH_8827_APS_EVT_DIS_MASK
   */
   T_HMH_ParaU16 Control_Dis;
   /** ApsPolicy: APS Policy.
      Selects the optimization criteria the Auto-Profile Switching (APS) mode
      is targeting for:
      - @ref APS_POLICY_DSUS
      - @ref APS_POLICY_DS
      - Default Value: @ref APS_POLICY_DS
   */
   T_HMH_ParaU16 Policy;
} T_HMH_CmdApsControlSet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_APS_CONTROL_SET_ ACK_APS_Control_Set
 *  @{
 */

/** Message ID for ACK_APS_Control_Set.  */
#define HMH_ACK_APS_CONTROL_SET 0x8827u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_APS_PRESELECT_DATA_SET_ CMD_APS_Preselect_Data_Set
 *  @{
 */

/** Message ID for CMD_APS_Preselect_Data_Set.  */
#define HMH_CMD_APS_PRESELECT_DATA_SET 0x8835u

/** Message properties for CMD_APS_Preselect_Data_Set.  */
#define HMH_CMD_APS_PRESELECT_DATA_SET_EXTEND (HMH_CMD_APS_PRESELECT_DATA_SET | PROP_VDSL | PROP_V3_X | PROP_IDLE )


/** The message configures preselection data for each VDSL profile which is used
    by the automatic profile switching (APS).They are used only if the APS feature is
    enabled AND the CD-check is switched on, both by @ref _MSG_CMD_APS_CONTROL_SET_.

@note
   The supported VDSL profiles are rated wrt. US0 usage, MAXNOMATPds, MaxFrequency.
   MAXNOMATPds and MaxFrequency are configured with this message. US0 usage is
   determined by G.993.2 for all profiles except 12b and 17a, for them it is configured
   with @ref _MSG_CMD_HS_VDSL2_PROFILE_CONTROL_. \n
   If there is one common best mode for each criteria, it is selected. In case
   of several common best modes, the one to select is the one with the lowest
   profile selector value of T_HMH_VdslProfileSel.
   If there is no common best mode (i.e. no mode(s) which is(are) best for each
   criteria), the APS algorithms will determine which one is expected to be best.
*/
typedef struct
{
   /** VDSL Profile Selector.
    To be applied for all VDSL profiles configured as "supported" with
    @ref _MSG_CMD_HS_VDSL2_PROFILE_CONTROL_ .
   */
   T_HMH_VdslProfileSel tVdslProfileSel;
   /** Reserved (padding) */
   T_HMH_ParaU16 Res;
   /** APS Preselect Data. */
   T_HMH_CmdApsPreselectDataSetSingle tPreselData;
} T_HMH_CmdApsPreselectDataSet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_APS_PRESELECT_DATA_SET_ ACK_APS_Preselect_Data_Set
 *  @{
 */

/** Message ID for ACK_APS_Preselect_Data_Set.  */
#define HMH_ACK_APS_PRESELECT_DATA_SET 0x8835u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_MODEM_FSM_EVENT_CONFIGURE_ CMD_Modem_FSM_Event_Configure
 *  @{
 */

/** Message ID for CMD_Modem_FSM_Event_Configure. */
#define HMH_CMD_MODEM_FSM_EVENT_CONFIGURE 0x8900u

/** Message properties for CMD_Modem_FSM_Event_Configure. */
#define HMH_CMD_MODEM_FSM_EVENT_CONFIGURE_EXTEND (HMH_CMD_MODEM_FSM_EVENT_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Parameter1: L2 Entry.
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8900_L2_ENTRY_MASK 0x0004u
/** Bit offset of HMH_8900_L2_ENTRY_MASK   */
#define HMH_8900_L2_ENTRY_POS 2

/** Parameter1: L2 Exit.
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8900_L2_EXIT_MASK 0x0002u
/** Bit offset of HMH_8900_L2_EXIT_MASK   */
#define HMH_8900_L2_EXIT_POS 1

/** Sets options for the modem state-machine. Enables/Disables autonomous
    messages for specific state transitions. The EVT message @ref _MSG_EVT_MODEM_FSM_STATE_GET_
    is generated after entering the particular modem state or when entering or
    exiting L2 power management state.
*/
typedef struct
{
   /** Modem State.
       Modem FSM state (See list starting at @ref XSM_RESET_MASK). Each bit of
       this bitfield is to be configured as
       - 0: Disabled
       - 1: Enabled
       - Default Value: 0x0FF38C3F
   */
   T_HMH_ParaU32 ModemState;
   /** Parameter1.
       Power management states. (See list starting at @ref HMH_8900_L2_ENTRY_MASK).
       The EVT message is generated after the transition was happening.
       Each bit of this bitfield is to be configured as
       - 0: Disabled
       - 1: Enabled
       - Default Value: 0x00000000
   */
   T_HMH_ParaU16 Parameter1;
} T_HMH_CmdModemFsmEventConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_MODEM_FSM_EVENT_CONFIGURE_ ACK_Modem_FSM_Event_Configure
 *  @{
 */

/** Message ID for ACK_Modem_FSM_Event_Configure. */
#define HMH_ACK_MODEM_FSM_EVENT_CONFIGURE 0x8900u

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_FAILURES_NE_EVENT_CONFIGURE_ CMD_Failures_NE_Event_Configure
 *  @{
 */

/** Message ID for CMD_Failures_NE_Event_Configure.  */
#define HMH_CMD_FAILURES_NE_EVENT_CONFIGURE 0x8901u

/** Message properties for CMD_Failures_NE_Event_Configure.  */
#define HMH_CMD_FAILURES_NE_EVENT_CONFIGURE_EXTEND (HMH_CMD_FAILURES_NE_EVENT_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Parameter0: ESE-NE.
    Excessive Severe Errors (ESE) Failure (=10 seconds SES), near-end.

    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8901_ESE_NE_EVT_MASK 0x2000u
/** Bit offset of HMH_8901_ESE_NE_EVT_MASK.  */
#define HMH_8901_ESE_NE_EVT_POS 13
/** Parameter0: LOL.
    LOL Failure (RFC 3728)
    (for ATU_C only)
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8901_LOL_NE_EVT_MASK 0x1000u
/** Bit offset of HMH_8901_LOL_NE_EVT_MASK.  */
#define HMH_8901_LOL_NE_EVT_POS 12
/** Parameter0: LOR Failure NE (G.FAST only).
    Loss of RMC Failure near-end (Section 7.4.1.2 of G997.2)
    - Default Value: @ref VNX_ENABLE
*/
#define CNTH_8901_LOR_NE_EVT_MASK 0x0010u
/** Parameter0: bit offset of CNTH_8901_LOR_NE_EVT_MASK.  */
#define CNTH_8901_LOR_NE_EVT_POS 4
/** Parameter0: LOM-NE.
    LOM failure near-end.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8901_LOM_NE_EVT_MASK 0x0008u
/** Bit offset of HMH_8901_LOM_NE_EVT_MASK.  */
#define HMH_8901_LOM_NE_EVT_POS 3
/** Parameter0: LOF-NE.
    LOF failure near-end (Section 7.1.1.1.2 of G997.1).
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8901_LOF_NE_EVT_MASK 0x0002u
/** Bit offset of HMH_8901_LOF_NE_EVT_MASK.  */
#define HMH_8901_LOF_NE_EVT_POS 1
/** Parameter0: LOS-NE.
    LOS failure near-end (Section 7.1.1.1.1 of G997.1)
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8901_LOS_NE_EVT_MASK 0x0001u
/** Bit offset of HMH_8901_LOS_NE_EVT_MASK.  */
#define HMH_8901_LOS_NE_EVT_POS 0


/** Enables/Disables the generation of EVENT messages (EVT) for specific near-end
    line failures. If the corresponding Enable bit for a line failure is set,
    then the modem firmware will send an autonomous message EVT_Line_Failure_NE_Get
    if this failure occurs. */
typedef struct
{
   /** Parameter0.
       Bitmap, description starting at @ref HMH_8901_ESE_NE_EVT_MASK. */
   T_HMH_ParaU16 Parameter0;
} T_HMH_CmdFailuresNeEventConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_FAILURES_NE_EVENT_CONFIGURE_ ACK_Failures_NE_Event_Configure
 *  @{
 */

/** Message ID for ACK_Failures_NE_Event_Configure.  */
#define HMH_ACK_FAILURES_NE_EVENT_CONFIGURE 0x8901u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_FAILURES_FE_EVENT_CONFIGURE_ CMD_Failures_FE_Event_Configure
 *  @{
 */

/** Message ID for CMD_Failures_FE_Event_Configure.  */
#define HMH_CMD_FAILURES_FE_EVENT_CONFIGURE 0x8902u

/** Message properties for CMD_Failures_FE_Event_Configure.  */
#define HMH_CMD_FAILURES_FE_EVENT_CONFIGURE_EXTEND (HMH_CMD_FAILURES_FE_EVENT_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Parameter0: ESE-FE.
    Excessive Severe Errors (ESE) Failure (=10 seconds SES), far-end.
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8902_ESE_FE_EVT_MASK 0x2000u
/** Bit offset of HMH_8902_ESE_FE_EVT_MASK.  */
#define HMH_8902_ESE_FE_EVT_POS 13
/** Parameter0: LOR Failure FE (G.FAST only).
    Loss of RMC Failure far-end (Section 7.4.2.2 of G997.2)
    - Default Value: @ref VNX_DISABLE
*/
#define CNTH_8902_LOR_FE_EVT_MASK 0x0010u
/** Parameter0: bit offset of CNTH_8902_LOR_FE_EVT_MASK.  */
#define CNTH_8902_LOR_FE_EVT_POS 4
/** Parameter0: LOM-FE.
    LOM failure far-end.
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8902_LOM_FE_EVT_MASK 0x0008u
/** Bit offset of HMH_8902_LOM_FE_EVT_MASK.  */
#define HMH_8902_LOM_FE_EVT_POS 3
/** Parameter0: LPR-FE.
    LPR failure far-end (Section 7.1.1.2.3 of G997.1)
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8902_LPR_FE_EVT_MASK 0x0004u
/** Bit offset of HMH_8902_LPR_FE_EVT_MASK.  */
#define HMH_8902_LPR_FE_EVT_POS 2
/** Parameter0: LOF-FE.
    LOF failure far-end (Section 7.1.1.2.2 of G997.1)
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8902_LOF_FE_EVT_MASK 0x0002u
/** Bit offset of HMH_8902_LOF_FE_EVT_MASK.  */
#define HMH_8902_LOF_FE_EVT_POS 1
/** Parameter0: LOS-FE.
    LOS failure far-end (Section 7.1.1.2.1 of G997.1)
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8902_LOS_FE_EVT_MASK 0x0001u
/** Bit offset of HMH_8902_LOS_FE_EVT_MASK.  */
#define HMH_8902_LOS_FE_EVT_POS 0

/** Enables/Disables the generation of EVENT messages (EVT) for specific far-end
   line failures. If the corresponding Enable bit for a line failure is set,
   then the modem firmware will send an autonomous message @ref _MSG_EVT_LINE_FAILURE_FE_GET_
   if this failure occurs. */
typedef struct
{
   /** Parameter0.
       Bitmap, description starting at @ref HMH_8902_LOM_FE_EVT_MASK. */
   T_HMH_ParaU16 Parameter0;
} T_HMH_CmdFailuresFeEventConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_FAILURES_FE_EVENT_CONFIGURE_ ACK_Failures_FE_Event_Configure
 *  @{
 */

/** Message ID for ACK_Failures_FE_Event_Configure.  */
#define HMH_ACK_FAILURES_FE_EVENT_CONFIGURE 0x8902u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_RE_INIT_NE_CONFIGURE_ CMD_Re_Init_NE_Configure
 *  @{
 */

/** Message ID for CMD_Re_Init_NE_Configure. */
#define HMH_CMD_RE_INIT_NE_CONFIGURE 0x8905u

/** Message properties for CMD_Re_Init_NE_Configure. */
#define HMH_CMD_RE_INIT_NE_CONFIGURE_EXTEND (HMH_CMD_RE_INIT_NE_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Parameter0: ESx (CPE only).
    x consecutive errored seconds (ES), near-end. x is a configurable number,
    set with @ref _MSG_CMD_RE_INIT_THRESH_RX_SET_.
   - Default: @ref VNX_DISABLE
*/
#define HMH_8905_ESX_NE_MASK 0x2000u
/** Bit offset of HMH_8905_ESX_NE_MASK.  */
#define HMH_8905_ESX_NE_POS 13
/** Parameter0: SESx.
    x consecutive severly errored seconds (SES), near-end. x is a configurable
    number.
    - Default Value: @ref VNX_ENABLE

    @note
    -#  In G.FAST (always) and in VDSL with RIPOLICY=1 "x" is configured with
       @ref _MSG_CMD_RE_INIT_THRESH_RX_SET_ or @ref _MSG_CMD_RE_INIT_THRESH_TX_SET_,
       (REINIT_TIME_THRESHOLD).
    -#  In VDSL with RIPOLICY=0 and in ADSL "x" is configured at CPE with @ref _MSG_CMD_RE_INIT_THRESH_RX_SET_.
    -#  x=10 corresponds to the former ESE failure reinit trigger
*/
#define HMH_8905_SESX_NE_MASK 0x1000u
/** Bit offset of HMH_8905_SESX_NE_MASK.  */
#define HMH_8905_SESX_NE_POS 12

/** Parameter0: FAST LOS (ADSL2/2+, VDSL2 only).
    "FAST LOS", Near-End, is a loss-of-signal failure based on a fast detection
    mechanism (10ms - 500ms). If enabled, showtime will be exited when FAST LOS is
    declared.
    - Default Value: @ref VNX_DISABLE

    @note
    -# "Fast LOS" is required for VDSL vectoring operation, otherwise the normal
        LOS should be used (even if FAST LOS is available there too.)
    -# If both "Fast LOS"  and normal "LOS" are enabled, in VDSL the "Fast LOS"
    becomes effective, whereas in ADSL the "Normal LOS" becomes effective.
    -# To use "Fast LOS" in ADSL, disable the normal LOS and enable the "FAST LOS".
    -# To use normal LOS in VDSL, disable the "FAST LOS" and enable LOS.
*/
#define HMH_8905_FASTLOS_NE_MASK 0x0800u
/** Bit offset of HMH_8905_FASTLOS_NE_MASK.  */
#define HMH_8905_FASTLOS_NE_POS 11
/** Parameter0: Failed message-based OH communication (all modes except ADSL1).
    If enabled (and showtime lock is disabled), showtime will be exited after
    failed OHC communication. (referring to "OHC" in G.992.3/5 and "EOC" in
    G.993.2 and G.9701).
    - Default Value: @ref VNX_ENABLE

    @note
    - The FW periodically tries to retrieve a far-end data through OHC communication.
      In case of repetitive and consecutive failures within a period of
      REINIT_TIME_THRESHOLD in G.FAST and of 30 seconds in VDSL/ADSL2/2+,
      showtime is left to FAIL (Suberror code: S_OH_MSG)
*/
#define HMH_8905_OHCFAIL_NE_MASK 0x0400u
/** Bit offset of HMH_8905_OHCFAIL_NE_MASK.  */
#define HMH_8905_OHCFAIL_NE_POS 10
/** Parameter0: Failed EOC communication (ADSL1 only).
    Showtime will be left in case of failed EOC communication.(Suberror code on
    entering FAIL state: S_EOC_G992_1)
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8905_EOCFAIL_ADSL1_NE_MASK 0x0200u
/** Bit offset of HMH_8905_EOCFAIL_ADSL1_NE_MASK.  */
#define HMH_8905_EOCFAIL_ADSL1_NE_POS 9
/** Parameter0: 32 CRCs, LP1 (ADSL-CO only).
    32 consecutive CRC errors in latency path 1 (LP1).
    - Default Value: @ref VNX_DISABLE

    @note
    -  "32 CRCs" is a reinit trigger and not a separate failure, but it is an
    alternative trigger condition for the line failures LOS_NE, LOS_FE and LOL_NE
    (the latter provided there is no LPR_FE). If the reinit trigger is met, these
    failures are reported with @ref _MSG_EVT_LINE_FAILURE_NE_GET_ and @ref _MSG_EVT_LINE_FAILURE_FE_GET_.
*/
#define HMH_8905_32CRC_LP1_NE_MASK 0x0080u
/** Bit offset of HMH_8905_32CRC_LP1_NE_MASK.  */
#define HMH_8905_32CRC_LP1_NE_POS 7
/** Parameter0: 32 CRCs, LP0 (ADSL-CO only).
    32 consecutive CRC errorsin latency path 0 (LP0).
    - Default Value: @ref VNX_DISABLE

    @note
    -  "32 CRCs" is a reinit trigger and not a separate failure, but it is an
    alternative trigger condition for the line failures LOS_NE, LOS_FE and LOL_NE
    (the latter provided there is no LPR_FE). If the reinit trigger is met, these
    failures are reported with @ref _MSG_EVT_LINE_FAILURE_NE_GET_ and @ref _MSG_EVT_LINE_FAILURE_FE_GET_.
*/
#define HMH_8905_32CRC_LP0_NE_MASK 0x0040u
/** Bit offset of HMH_8905_32CRC_LP0_NE_MASK.  */
#define HMH_8905_32CRC_LP0_NE_POS 6

/** Parameter0: LOW-ETR (G.FAST CPE only).
    Low ETR condition for declaring a High_BER event.
    
    For debug/test purposes only (see note)!
    - Default Value: @ref VNX_DISABLE

    @note
    The reinit criteria "LOW-ETR" is defined for both sides, CO and CPE.
    Enabling/disabling is done implicitely be a special value (0) of the
    CO configured MIB parameters LOW-ETR-THRESHOLDus/ds. The CPE receives
    LOW-ETR-THRESHOLDds during SOC phase with O-MSG1. This control bit is
    a local CPE means to force disabling of the LOW-ETR trigger for
    debug/test purposes. Enabling cannot be forced locally.
*/
#define HMH_8905_ETR_LOW_NE_MASK 0x0020u
/** Bit offset of HMH_8905_ETR_LOW_NE_MASK.  */
#define HMH_8905_ETR_LOW_NE_POS 5

/** Parameter0: LOR (G.FAST only).
    Loss-of-RMC, Near-End.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8905_LOR_NE_MASK 0x0010u
/** Bit offset of HMH_8905_LOR_NE_MASK.  */
#define HMH_8905_LOR_NE_POS 4
/** Parameter0: LOM.
    Loss-of-Margin, Near-End.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8905_LOM_NE_MASK 0x0008u
/** Bit offset of HMH_8905_LOM_NE_MASK.  */
#define HMH_8905_LOM_NE_POS 3

/* Pos 2 unused at NE , contains LPR at FE */

/** Parameter0: LOF (VDSL/ADSL only).
    Loss-of-Frame, Near-End.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8905_LOF_NE_MASK 0x0002u
/** Bit offset of HMH_8905_LOF_NE_MASK.  */
#define HMH_8905_LOF_NE_POS 1
/** Parameter0: LOS.
    Loss-of-Signal, Near-End.
    - Default Value: @ref VNX_ENABLE

    @note
    Another, additional "Fast LOS" trigger was introduced for vectoring, see
    description at @ref HMH_8905_FASTLOS_NE_MASK about how both settings work
    together.
 */
#define HMH_8905_LOS_NE_MASK 0x0001u
/** Bit offset of HMH_8905_LOS_NE_MASK.  */
#define HMH_8905_LOS_NE_POS 0


/** Parameter1: LPD BC0 (PTM in VDSL/ADSL only).
    Loss of Packet Delineation (LPD) failure in bearer channel 0, near-end. 
    
    For any bearer NPD and OOS shall be enabled exclusively only, not together!
    - Default Value: @ref VNX_DISABLE

    @note
    LPD is a customer-specific non-standard failure which is similar to OOS (but
    not the same). The underlying lpd defect is defined as oos anomaly lasting for 4 OH frames
   (not OH superframes!) and no sef defect. Same persistency time as for OOS (15s).
*/
#define HMH_8905_LPD_BC0_NE_MASK 0x0010u
/** Bit offset of HMH_8905_LPD_BC0_NE_MASK.  */
#define HMH_8905_LPD_BC0_NE_POS 4

/** Parameter1: NPD BC0 (PTM in VDSL/ADSL only).
    No Packet Delineation (NPD) failure in bearer channel 0, near-end. 
    
    For any bearer NPD and OOS shall be enabled exclusively only, not together!
    - Default Value: @ref VNX_DISABLE

    @note
    NPD is a customer-specific non-standard failure. It corresponds to OOS at
    initial Showtime entry. Same persistency time as for OOS (15s).
*/
#define HMH_8905_NPD_BC0_NE_MASK 0x0008u
/** Bit offset of HMH_8905_NPD_BC0_NE_MASK.  */
#define HMH_8905_NPD_BC0_NE_POS 3

/** Parameter1: OOS BC0 (PTM in VDSL/ADSL only).
    Out-of-Sync (OOS) failure in bearer channel 0, near-end.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8905_OOS_BC0_NE_MASK 0x0004u
/** Bit offset of HMH_8905_OOS_BC0_NE_MASK.  */
#define HMH_8905_OOS_BC0_NE_POS 2

/** Parameter1:  LCD BC0 (ATM in VDSL/ADSL only).
    Enable Bit for reinit trigger "Loss-of-Cell-Delineation failure" in bearer channel 0, near-end.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8905_LCD_BC0_NE_MASK 0x0002u
/** Bit offset of HMH_8905_LCD_BC0_NE_MASK.  */
#define HMH_8905_LCD_BC0_NE_POS 1

/** Parameter1: NCD BC0 (ATM in VDSL/ADSL only).
    Enable Bit for reinit trigger "No-Cell-Delineation failure" in bearer channel 0, near-end.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8905_NCD_BC0_NE_MASK 0x0001u
/** Bit offset of HMH_8905_NCD_BC0_NE_MASK.  */
#define HMH_8905_NCD_BC0_NE_POS 0


/** Configures reinitialization triggers for near-end failure conditions in SHOWTIME.

    @note
    In G.FAST the reinit triggers LOS, LOR, LOM and those summarized in
    the standard as "High_BER" event (SESx, OHCFAIL, ETR_LOW) are mandatory
    G.9701 features and are therefore enabled by default.
    Persistency thresholds for them are configured at CO, the ones for CPE
    are sent during SOC phase (no special values for disabling them except ETR_LOW).
 */
typedef struct
{
   /** Parameter0.
       Bitmap, description starting at @ref HMH_8905_ESX_NE_MASK.
   */
   T_HMH_ParaU16 Parameter0;
    /** Parameter1 (for VDSL/ADSL only).
        TPS-TC reinit triggers. Bitmap, description starting at @ref HMH_8905_LPD_BC0_NE_MASK.
    */
  T_HMH_ParaU16 Parameter1;
} T_HMH_CmdReInitNeConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_RE_INIT_NE_CONFIGURE_ ACK_Re_Init_NE_Configure
 *  @{
 */

/** Message ID for ACK_Re_Init_NE_Configure. */
#define HMH_ACK_RE_INIT_NE_CONFIGURE 0x8905u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_RE_INIT_FE_CONFIGURE_ CMD_Re_Init_FE_Configure
 *  @{
 */

/** Message ID for CMD_Re_Init_FE_Configure. */
#define HMH_CMD_RE_INIT_FE_CONFIGURE 0x8906u

/** Message properties for CMD_Re_Init_FE_Configure.  */
#define HMH_CMD_RE_INIT_FE_CONFIGURE_EXTEND (HMH_CMD_RE_INIT_FE_CONFIGURE | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Parameter0: ESEx.
    Excessive Severe Errors (ESE) failure, far-end. 
    1. G.FAST-CO: 
       Generalized Excessive Severe Errors (ESEx-FE) failure far-end (= x seconds 
       of SES-FE). "x" is the REINIT_TIME_THRESHOLD sent to CPE, configured with 
       @ref _MSG_CMD_RE_INIT_THRESH_TX_SET_.
    2. In all other cases (G.FAST-CPE, VDSL, ADSL) x=10.
    - Default: @ref VNX_DISABLE
*/
#define HMH_8906_ESEX_FE_MASK 0x0020u
/** Bit offset of HMH_8906_ESEX_FE_MASK.  */
#define HMH_8906_ESEX_FE_POS 5

/* ..._POS4: reserved */

/** Parameter0: LOM-FE.
    Loss-of-Margin failure, far-end.
    - Default: @ref VNX_DISABLE
*/
#define HMH_8906_LOM_FE_MASK 0x0008u
/** Bit offset of HMH_8906_LOM_FE_MASK.  */
#define HMH_8906_LOM_FE_POS 3
/** Parameter0: LPR-FE.
    Loss-of-Power failure, far-end.
    - Default: @ref VNX_DISABLE
*/
#define HMH_8906_LPR_FE_MASK 0x0004u
/** Bit offset of HMH_8906_LPR_FE_MASK.  */
#define HMH_8906_LPR_FE_POS 2
/** Parameter0: LOF-FE.
    Loss-of-Frame failure, far-end.
    - Default: @ref VNX_DISABLE
*/
#define HMH_8906_LOF_FE_MASK 0x0002u
/** Bit offset of HMH_8906_LOF_FE_MASK.  */
#define HMH_8906_LOF_FE_POS 1
/** Parameter0: LOS-FE.
    Loss-of-Signal failure, far-end.
    - Default: @ref VNX_DISABLE
*/
#define HMH_8906_LOS_FE_MASK 0x0001u
/** Bit offset of HMH_8906_LOS_FE_MASK.  */
#define HMH_8906_LOS_FE_POS 0

/** Parameter1: LPD BC0 (PTM in VDSL/ADSL only).
    Loss of Packet Delineation (LPD) failure in bearer channel 0, far-end. 
    
    For any bearer NPD and OOS shall be enabled exclusively only, not together!
    - Default: @ref VNX_DISABLE

    @note
    LPD is a customer-specific non-standard failure which is similar to OOS (but not the same).
    The underlying lpd defect is defined as oos anomaly lasting for 4 OH frames
    (not OH superframes!) and no sef defect. Persistency time of the defect is 15s
    to trigger reinit.
*/
#define HMH_8906_LPD_BC0_FE_MASK 0x0010u
/** Bit offset of HMH_8906_LPD_BC0_FE_MASK.  */
#define HMH_8906_LPD_BC0_FE_POS 4

/** Parameter1: NPD BC0 (PTM in VDSL/ADSL only).
    No Packet Delineation (NPD) failure in bearer channel 0, far-end.
    
    For any bearer NPD and OOS shall be enabled exclusively only, not together!
    - Default: @ref VNX_DISABLE

    @note
    NPD is a customer-specific failure. It corresponds to OOS at
    initial Showtime entry. Persistency time of the oos anomaly is 15s
    to trigger reinit.
*/
#define HMH_8906_NPD_BC0_FE_MASK 0x0008u
/** Bit offset of HMH_8906_NPD_BC0_FE_MASK.  */
#define HMH_8906_NPD_BC0_FE_POS 3
/** Parameter1: OOS-FE BC0.
    Out-of-Sync (OOS) failure in bearer channel 0, far-end.
    - Default: @ref VNX_DISABLE
*/
#define HMH_8906_OOS_BC0_FE_MASK 0x0004u
/** Bit offset of HMH_8906_OOS_BC0_FE_MASK.  */
#define HMH_8906_OOS_BC0_FE_POS 2

/** Parameter1: LCD-FE BC0.
    Loss-of-Cell-Delineation failure in bearer channel 0, far-end.
    - Default: @ref VNX_DISABLE
*/
#define HMH_8906_LCD_BC0_FE_MASK 0x0002u
/** Bit offset of HMH_8906_LCD_BC0_FE_MASK.  */
#define HMH_8906_LCD_BC0_FE_POS 1

/** Parameter1: NCD-FE BC0.
    No-Cell-Delineation failure in bearer channel 0, far-end.
    - Default: @ref VNX_DISABLE
*/
#define HMH_8906_NCD_BC0_FE_MASK 0x0001u
/** Bit offset of HMH_8906_NCD_BC0_FE_MASK.  */
#define HMH_8906_NCD_BC0_FE_POS 0

/** Configures Reinitialization triggers for far-end failure conditions in Showtime. */
typedef struct
{
    /** Parameter0.
       Bitmap, description starting at @ref HMH_8906_ESEX_FE_MASK.
    */
    T_HMH_ParaU16 Parameter0;
    /** Parameter1.
       Bitmap, description starting at @ref HMH_8906_LPD_BC0_FE_MASK.
    */
    T_HMH_ParaU16 Parameter1;
 } T_HMH_CmdReInitFeConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_RE_INIT_FE_CONFIGURE_ ACK_Re_Init_FE_Configure
 *  @{
 */

/** Message ID for ACK_Re_Init_FE_Configure.  */
#define HMH_ACK_RE_INIT_FE_CONFIGURE 0x8906u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_MULTIMODE_PRIO_SET_ CMD_Multimode_Prio_Set
 *  @{
 */

/** Message ID for CMD_Multimode_Prio_Set.  */
#define HMH_CMD_MULTIMODE_PRIO_SET 0x8501u

/** Message properties for CMD_Multimode_Prio_Set.  */
#define HMH_CMD_MULTIMODE_PRIO_SET_EXTEND (HMH_CMD_MULTIMODE_PRIO_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

#define HMH_CMD_MULTIMODE_PRIO_SET_ANNEX_DISABLED 0xFFFF

/** The message defines priorities for the various flavours/annexes (at CO only)
   and simultaneously if they are supported or not (XTSE info, at CO and CPE.
   Priorities must be assigned uniquely. "1" represents the highest priority.
   "FFFFH" is a special value indicating the mode is not supported (and thus no
   priority was assigned). Any priority different from FFFFH indicates the mode
   is supported(capability).
   @note
   -# To run a T1.413 mode it must get assigned priority 1.
   -# With Annex L Mask1 and Annex L Mask2 the Geminax feature of forcing Annex L
      can be configured. */
typedef struct
{
   /** Priority for G.FAST.
   - Default Value: 0001H
   */
   T_HMH_ParaU16 PrioFAST;
   /** Priority for G.993.5 (Vectoring).
   - Default Value: 0002H
   */
    T_HMH_ParaU16 PrioVector;
   /** Priority for G.993.2 (Vectoring friendly).
   - Default Value: FFFFH
   */
    T_HMH_ParaU16 PrioVectorFriendly;
   /** Priority for G.993.2 (native).
   - Default Value: 0003H
   */
   T_HMH_ParaU16 PrioV2;
   /** Priority for G.992.5, Annex M.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2pM;
   /** Priority for G.992.1, Annex A.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA1A;
   /** Priority for G.992.1, Annex B.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA1B;
   /** Priority for G.992.3, Annex I.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2I;
   /** Priority for G.992.3, Annex J.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2J;
   /** Priority for G.992.5, Annex I.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2pI;
   /** Priority for G.992.5, Annex J.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2pJ;
   /** Priority for G.992.3, Annex A.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2A;
   /** Priority for G.992.3, Annex B.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2B;
   /** Priority for G.992.3, Annex L, US Mask1.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2Lm1;
   /** Priority for G.992.3, Annex L, US Mask2.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2Lm2;
   /** Priority for G.992.3, Annex M.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2M;
   /** Priority for G.992.5, Annex B.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA2pB;
   /** Priority for G.992.5, Annex A.
   - Default Value: 0004H
   */
   T_HMH_ParaU16 PrioA2pA;
   /** Priority for ANSI T1.413.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioT1413;
   /** Priority for T1.413, ETSI 101388 Annex C.
   ADSL-over-ISDN operation using T1.413 startup.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioT1413EtsiC;
   /** Priority for T1.413, "TI Mode".
   Proprietary "TI-Mode".
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioT1413Ti;
   /** Priority for G.992.2 (ADSL Lite), Annex A.
   - Default Value: FFFFH
   */
   T_HMH_ParaU16 PrioA1Lite_A;
} T_HMH_CmdMultimodePrioSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_MULTIMODE_PRIO_SET_ ACK_Multimode_Prio_Set
 *  @{
 */

/** Message ID for ACK_Multimode_Prio_Set.  */
#define HMH_ACK_MULTIMODE_PRIO_SET 0x8501u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_TDD_SET_ CMD_Tdd_Set
 *  @{
 */

/** Message ID for CMD_Tdd_Set.  */
#define HMH_CMD_TDD_SET 0x8F05u

/** Message properties for CMD_Tdd_Set.  */
#define HMH_CMD_TDD_SET_EXTEND (HMH_CMD_TDD_SET | PROP_FAST | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures TDD frame related parameters. */
typedef struct
{
    /** Number of symbol periods in a TDD frame (MF).
    (Chapter 7.1.1 of G.997.2)
    - Valid values: 23 and 36.
    - Default Value: 36
    */
    T_HMH_ParaU16 TddMf;
    /** Number of downstream symbol periods in a TDD frame (Mds).
    (Chapter 7.1.2 of G.997.2)
    - Range: Integer values from 10..32 (if MF=36) and 6..19 (if MF=23)
    - Default Value: 28

    @note
    The number of US symbol periods in a TDD frame is calculated as Mus = MF-1-Mds.
    */
    T_HMH_ParaU16 TddMds;
    /** Cyclic Extension (CE).
    (Chapter 7.1.3 of G.997.2)
    The cyclic extension (L<SUB>CP</SUB>) is configured by the m value due to
    L<SUB>CP</SUB>= m * N/64, with valid integer m values of  4, 8, 10, 12, 14, 16, 20, 24, 30 and 33.
    N is the tone index of highest supported DS tone for the enabled profile (see Table 6-1/G.9701)
    plus one.
    - Default Value: 10
    */
    T_HMH_ParaU16 CeLength;
} T_HMH_CmdTddSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_TDD_SET_ ACK_Tdd_Set
 *  @{
 */

/** Message ID for ACK_Tdd_Set.  */
#define HMH_ACK_TDD_SET 0x8F05u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DBG_FAST_VCE_OUTPUT_SET_ CMD_DBG_FAST_VCE_Output_Set
 *  @{
 */

/** Message ID for CMD_DBG_FAST_VCE_Output_Set.  */
#define HMH_CMD_DBG_FAST_VCE_OUTPUT_SET 0xB3D0u

/** Message properties for CMD_DBG_FAST_VCE_Output_Set.  */
#define HMH_CMD_DBG_FAST_VCE_OUTPUT_SET_EXTEND (HMH_CMD_DBG_FAST_VCE_OUTPUT_SET | PROP_FAST | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** The message configures parameters for the initialization which normally
don't have to be configured by the user in a system. Most of them are provided
by the vectoring control entity (VCE) then.
*/
typedef struct
{
    /** Initial value of time gap Tg1'.
    Initial value of time gap Tg1' (in samples) between (after) DS and US to be used
    by the FTU-R at the start of R-P-VECTOR 1 stage. The value is normally determined
    by the VCE. Communicated from FTU-O to FTU-R with O-Signature, Field 11.
    - Default: 850; for 106 MHz Profile
    - Default: 1854; for 212 MHz Profile
    @note
    - The default values correspond to a maximum expected loop length of 400m.
    */
    T_HMH_ParaU16 InitTg;
    /** Initial value of time gap Tg2.
    Initial value of time gap Tg2 (in samples) between (after) DS and US at the FTU-O.
    The value is normally determined by the VCE.
    - Default: 850; for 106 MHz Profile
    - Default: 2331; for 212 MHz Profile
    @note
    - The default values correspond to a maximum expected loop length of 400m.
    */
    T_HMH_ParaU16 InitTg2;
    /** Nprobe_us.
    Upstream probe sequence length (Nprobe_us). Valid values are multiples of 4.
    The value is normally determined by the VCE. Transmitted in O-Signature, Field 12.
    - Min. Value: 4
    - Max. Value: 128
    - Default Value: 16
    */
    T_HMH_ParaU16 nProbeUs;
    /** Nprobe_ds.
    Downstream probe sequence length (Nprobe_ds).  Valid values are multiples of 4.
    The value is normally determined by the VCE. Transmitted in O-Signature, Field 15.
    - Min. Value: 4
    - Max. Value: 128
    - Default Value: 16
    */
    T_HMH_ParaU16 nProbeDs;
    /** US Probe Sequence Descriptor.
    Defines the probe sequence allocated by the VCE to be modulated on the upstream
    sync symbols. Transmitted in O-Signature, Field 13. The length of the field is
    derived as Nprobe_us/4 bytes.
    Default: 66666666H [8];

    @note
    Per default 66H is written to each byte corresponding to the sequence 10,01,10,01;
    1st element is mapped on bits [1:0].
    */
    T_HMH_ParaU32 aProbeSeqUs[8];
    /** DS Probe Sequence Descriptor.
    Defines the probe sequence allocated by the VCE to be modulated on the downstream
    sync symbols. Transmitted in O-Signature, Field 16. The length of the field is
    derived as Nprobe_ds/4 bytes.
    Default: 66666666H [8];

    @note
    Per default 66H is written to each byte corresponding to the sequence 10,01,10,01;
    1st element is mapped on bits [1:0].
    */
    T_HMH_ParaU32 aProbeSeqDs[8];
    /** TimeMarkerUs.
    Time marker indicating the start of upstream probe sequence. It indicates the
    index of the upstream probe sequence element that would have been transmitted
    at the superframe in which O-P-SYNCHRO 1-1 signal was sent.
    The value is normally provided by the VCE. Transmitted in O-Signature, Field 17.
    - Min. Value: 0
    - Max. Value: 127
    - Default Value: 0
    */
    T_HMH_ParaU16 TimeMarkerUs;
    /** TimeMarkerDs.
    Time marker indicating the start of downstream probe sequence. It indicates the
    index of the upstream probe sequence element that would have been transmitted
    at the superframe in which O-P-SYNCHRO 1-1 signal was sent.
    The value is normally provided by the VCE. Transmitted in O-Signature, Field 18.
    - Min. Value: 0
    - Max. Value: 127
    - Default Value: 0
    */
    T_HMH_ParaU16 TimeMarkerDs;
    /** Number of US symbols (Sus).
    Transmitted in O-Signature, Field 19. Range from 3 to Mus.
    - Min. Value:  3
    - Max. Value: Mus
    - Default: Mus; (see note at @ref TddMds )
    */
    T_HMH_ParaU16 Sus;
    /** Number of DS symbols for SNR estimation (Sds_snr).
    The number of downstream data symbols in a logical frame that may be used
    during the initialization for SNR estimation starting from the O-P-PRM-UPDATE 1.
    The value of Sds-snr shall be higher or equal to downstream MNDSNOI.
    Transmitted in O-Signature, Field 22.
    - Min. Value:  4
    - Max. Value: 32
    - Default Value: 28
    */
    T_HMH_ParaU16 SdsSnr;
    /** RMC offset US.
    The upstream RMC offset in number of symbols.
    The valid range is from 1 to min(Mus -1, floor(Tack_max_R/Tsymb)-2).
    Transmitted in O-Signature, Field 20.
    - Min. Value:  1
    - Max. Value: min(Mus -1, floor(Tack_max_R/Tsymb)-2)
    - Default Value: 3

    @note
    This will be a fixed value depending on IPTC capabilities. Once known, the
    parameter can be removed.
    */
    T_HMH_ParaU16 RmcUsOffset;
} T_HMH_CmdDbgFastVceOutputSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DBG_FAST_VCE_OUTPUT_SET_ ACK_DBG_FAST_VCE_Output_Set
 *  @{
 */

/** Message ID for ACK_DBG_FAST_VCE_Output_Set.  */
#define HMH_ACK_DBG_FAST_VCE_OUTPUT_SET 0xB3D0u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DBG_FAST_TX_BETA_LENGTH_SET_ CMD_DBG_FAST_Tx_Beta_Length_Set
 *  @{
 */

/** Message ID for CMD_DBG_FAST_Tx_Beta_Length_Set.  */
#define HMH_CMD_DBG_FAST_TX_BETA_LENGTH_SET 0xB3D1u

/** Message properties for CMD_DBG_FAST_Tx_Beta_Length_Set.  */
#define HMH_CMD_DBG_FAST_TX_BETA_LENGTH_SET_EXTEND (HMH_CMD_DBG_FAST_TX_BETA_LENGTH_SET | PROP_FAST | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Sets the transmit window length. */
typedef struct
{
    /** Transmit Window Length (Beta).
    - Valid values: 64, 128
    - Default: 128
    */
    T_HMH_ParaU16 TxBetaLen;
} T_HMH_CmdDbgFastTxBetaLengthSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DBG_FAST_TX_BETA_LENGTH_SET_ ACK_DBG_FAST_Tx_Beta_Length_Set
 *  @{
 */

/** Message ID for ACK_DBG_FAST_Tx_Beta_Length_Set.  */
#define HMH_ACK_DBG_FAST_TX_BETA_LENGTH_SET 0xB3D1u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DBG_FAST_VECTOR_BAND_SET_ CMD_DBG_FAST_Vector_Band_Set
 *  @{
 */

/** Message ID for CMD_DBG_FAST_Vector_Band_Set.  */
#define HMH_CMD_DBG_FAST_VECTOR_BAND_SET 0xB3D2u

/** Message properties for CMD_DBG_FAST_Vector_Band_Set.  */
#define HMH_CMD_DBG_FAST_VECTOR_BAND_SET_EXTEND (HMH_CMD_DBG_FAST_VECTOR_BAND_SET | PROP_FAST | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** The message configures the vectored bands for the initialization. For debug
and test purposes only. Normally they don't have to be configured by the user in
a system but are provided by the vectoring control entity (VCE). Sent from FTU-O
to FTU-R with O-VECTOR-FEEDBACK.
*/
typedef struct
{
    /** Number of Vectored Bands.
    - Min. Value: 0D
    - Max. Value: 8D
    - Default Value: 1D
    */
    T_HMH_ParaU16 NumVecBands;
    /** TX Band Descriptor.
    Band Descriptor for transmit band definition consisting of the first and the
    last tone index of the band.
    
    Default Values (Profile 106):
    - Band[0].First = 43   
    - Band[0].Last = 2047
    
    Default Values (Profile 212):
    - Band[0].First = 43   
    - Band[0].Last = 4095
    */
    T_HMH_VnxToneIndex Band[8];
} T_HMH_CmdDbgFastVectorBandSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DBG_FAST_VECTOR_BAND_SET_ ACK_DBG_FAST_Vector_Band_Set
 *  @{
 */

/** Message ID for ACK_DBG_FAST_Vector_Band_Set.  */
#define HMH_ACK_DBG_FAST_VECTOR_BAND_SET 0xB3D2u

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_BAND_CONTROL_TX_SET_ CMD_Band_Control_Tx_Set
 *  @{
 */

/** Message ID for CMD_Band_Control_Tx_Set.  */
#define HMH_CMD_BAND_CONTROL_TX_SET 0x8824u

/** Message properties for CMD_Band_Control_Tx_Set.  */
#define HMH_CMD_BAND_CONTROL_TX_SET_EXTEND (HMH_CMD_BAND_CONTROL_TX_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** The message configures the transmit bands.
    For normal operation (Showtime) it is applicable at CO side only and effective
    in VDSL and G.FAST.
    In DMTscope (transition to "TEST" state) the message is applicable at both CO
    and CPE and effective in VDSL, G.FAST and also ADSL.
*/
typedef struct
{
    /** Selector */
    T_HMH_CmdBandControlTxSetSel Selector;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res;
    /** Tx band control */
    T_HMH_CmdBandControlTxSetSingle tBandControlTxSet;
} T_HMH_CmdBandControlTxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_BAND_CONTROL_TX_SET_ ACK_Band_Control_Tx_Set
 *  @{
 */

/** Message ID for ACK_Band_Control_TX_Set.  */
#define HMH_ACK_BAND_CONTROL_TX_SET 0x8824u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_BAND_CONTROL_RX_SET_ CMD_Band_Control_Rx_Set
 *  @{
 */

/** Message ID for CMD_Band_Control_Rx_Set.  */
#define HMH_CMD_BAND_CONTROL_RX_SET 0x8825u

/** Message properties for CMD_Band_Control_Rx_Set.  */
#define HMH_CMD_BAND_CONTROL_RX_SET_EXTEND (HMH_CMD_BAND_CONTROL_RX_SET | PROP_FAST | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Controls the to be used receive bands. */
typedef struct
{
    /** Selector */
    T_HMH_CmdBandControlRxSetSel Selector;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res;
    /** Tx band control */
    T_HMH_CmdBandControlRxSetSingle tBandControlRxSet;
} T_HMH_CmdBandControlRxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_BAND_CONTROL_RX_SET_ ACK_Band_Control_Rx_Set
 *  @{
 */

/** Message ID for ACK_Band_Control_Rx_Set.  */
#define HMH_ACK_BAND_CONTROL_RX_SET 0x8825u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_RFI_BAND_CONTROL_SET_ CMD_RFI_Band_Control_Set
 *  @{
 */

/** Message ID for CMD_RFI_Band_Control_Set.  */
#define HMH_CMD_RFI_BAND_CONTROL_SET 0x882Bu

/** Message properties for CMD_RFI_Band_Control_Set.  */
#define HMH_CMD_RFI_BAND_CONTROL_SET_EXTEND (HMH_CMD_RFI_BAND_CONTROL_SET | PROP_FAST | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Sets the RFI bands to be notched out in the PSD.
   (Chapter 7.3.1.2.10 of G.997.1 [12]) and  Chapter 7.1.2.7 of G.997.2)
*/
typedef struct
{
    /** Selector */
    T_HMH_CmdRfiBandControlSetSel Selector;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res;
    /** Tx band control */
    T_HMH_CmdRfiBandControlSetSingle tRfiBandControlSet;
} T_HMH_CmdRfiBandControlSet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_RFI_BAND_CONTROL_SET_ ACK_RFI_Band_Control_Set
 *  @{
 */

/** Message ID for ACK_RFI_Band_Control_Set.  */
#define HMH_ACK_RFI_BAND_CONTROL_SET 0x882Bu

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_IAR_BAND_SELECT_ CMD_IAR_Band_Select
 *  @{
 */

/** Message ID for CMD_IAR_Band_Select.  */
#define HMH_CMD_IAR_BAND_SELECT 0x8F01u

/** Message properties for CMD_IAR_Band_Select.  */
#define HMH_CMD_IAR_BAND_SELECT_EXTEND (HMH_CMD_IAR_BAND_SELECT | PROP_FAST | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** IarBandMap: IAR band 11 from 144000-148000 kHz (subcarriers 2782 to 2860;
    relevant for 212 MHz Profile only).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR11_NOTCH_MASK 0x0800u
/** IarBandMap: Bit offset of HMH_8F01_IAR11_NOTCH_MASK.  */
#define HMH_8F01_IAR11_NOTCH_POS 11
/** IarBandMap: IAR band 10 from 70000-70500 kHz (subcarriers 1352 to 1363).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR10_NOTCH_MASK 0x0400u
/** IarBandMap: Bit offset of HMH_8F01_IAR10_NOTCH_MASK.  */
#define HMH_8F01_IAR10_NOTCH_POS 10
/** IarBandMap: IAR band 9  from 50000-54000 kHz (subcarriers 966 to 1044).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR09_NOTCH_MASK 0x0200u
/** IarBandMap: Bit offset of HMH_8F01_IAR09_NOTCH_MASK.  */
#define HMH_8F01_IAR09_NOTCH_POS 9
/** IarBandMap: IAR band 8  from 28000-29700 kHz (subcarriers 541 to 574).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR08_NOTCH_MASK 0x0100u
/** IarBandMap: Bit offset of HMH_8F01_IAR08_NOTCH_MASK.  */
#define HMH_8F01_IAR08_NOTCH_POS 8
/** IarBandMap: IAR band 7  from 24890-24990 kHz (subcarriers 480 to 483).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR07_NOTCH_MASK 0x0080u
/** IarBandMap: Bit offset of HMH_8F01_IAR07_NOTCH_MASK.  */
#define HMH_8F01_IAR07_NOTCH_POS 7
/** IarBandMap: IAR band 6  from 21000-21450 kHz (subcarriers 405 to 415).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR06_NOTCH_MASK 0x0040u
/** IarBandMap: Bit offset of HMH_8F01_IAR06_NOTCH_MASK.  */
#define HMH_8F01_IAR06_NOTCH_POS 6
/** IarBandMap: IAR band 5  from 18068-18168 kHz (subcarriers 349 to 352).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR05_NOTCH_MASK 0x0020u
/** IarBandMap: Bit offset of HMH_8F01_IAR05_NOTCH_MASK.  */
#define HMH_8F01_IAR05_NOTCH_POS 5
/** IarBandMap: IAR band 4  from 14000-14350 kHz (subcarriers 270 to 278).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR04_NOTCH_MASK 0x0010u
/** IarBandMap: Bit offset of HMH_8F01_IAR04_NOTCH_MASK.  */
#define HMH_8F01_IAR04_NOTCH_POS 4
/** IarBandMap: IAR band 3  from 10100-10150 kHz (subcarriers 195 to 197).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR03_NOTCH_MASK 0x0008u
/** IarBandMap: Bit offset of HMH_8F01_IAR03_NOTCH_MASK.  */
#define HMH_8F01_IAR03_NOTCH_POS 3
/** IarBandMap: IAR band 2  from 7000-7300 kHz (subcarriers 135 to 142).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR02_NOTCH_MASK 0x0004u
/** IarBandMap: Bit offset of HMH_8F01_IAR02_NOTCH_MASK.  */
#define HMH_8F01_IAR02_NOTCH_POS 2
/** IarBandMap: IAR band 1  from 3500-4000 kHz (subcarriers 67 to 78).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR01_NOTCH_MASK 0x0002u
/** IarBandMap: Bit offset of HMH_8F01_IAR01_NOTCH_MASK.  */
#define HMH_8F01_IAR01_NOTCH_POS 1
/** IarBandMap: IAR band 0 from 1800-2000 kHz (subcarriers 34 to 39).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F01_IAR00_NOTCH_MASK 0x0001u
/** IarBandMap: Bit offset of HMH_8F01_IAR00_NOTCH_MASK.  */
#define HMH_8F01_IAR00_NOTCH_POS 0


/** Defines for each International Amateur Radio (IAR) band whether notching it
    out in the PSD has to be enabled or not.
   (Chapter 7.1.2.8 of G.997.2)
*/
typedef struct
{
    /** IAR bands control map.
    Bitmap, description starting at @ref HMH_8F01_IAR11_NOTCH_MASK. Setting a bit
    to 1 means notching this band out.  */
    T_HMH_ParaU16 IarBandMap;
} T_HMH_CmdIarBandSelect;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_IAR_BAND_SELECT_ ACK_IAR_Band_Select
 *  @{
 */

/** Message ID for ACK_IAR_Band_Select.  */
#define HMH_ACK_IAR_BAND_SELECT 0x8F01u

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_OH_RATE_SET_ CMD_OH_Rate_Set
 *  @{
 */

/** Message ID for CMD_OH_Rate_Set.  */
#define HMH_CMD_OH_RATE_SET 0x8804u

/** Message properties for CMD_OH_Rate_Set.  */
#define HMH_CMD_OH_RATE_SET_EXTEND (HMH_CMD_OH_RATE_SET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures the minimum rate of the message based overhead and assigns the
latency path for it (Section 7.3.1.5 of G.997.1).
In ADSL mode, the message is applicable only for ADSL2/2+.
*/
typedef struct
{
   /** Selector. */
   T_HMH_CmdOhRateSetSel  Selector;
   /** Reserved (padding) */
   T_HMH_ParaU16 Res;
   /** OH Rate Setup. */
   T_HMH_CmdOhRateSetSingle tConfig;
   } T_HMH_CmdOhRateSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_OH_RATE_SET_ ACK_OH_Rate_Set
 *  @{
 */

/** Message ID for ACK_OH_Rate_Set.  */
#define HMH_ACK_OH_RATE_SET 0x8804u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_RMC_CONFIGURE_ CMD_RMC_Configure
 *  @{
 */

/** Message ID for CMD_RMC_Configure.  */
#define HMH_CMD_RMC_CONFIGURE 0x8F08u

/** Message properties for CMD_RMC_Configure.  */
#define HMH_CMD_RMC_CONFIGURE_EXTEND (HMH_CMD_RMC_CONFIGURE | PROP_FAST| PROP_V6_X | PROP_IDLE)

/** Configures the Robust Management Channel (RMC). */
typedef struct
{
    /** Target Noise Margin for RMC: TARSNRM-RMCds.
    (Section 7.1.6.1 of G.997.2).
    - Range: 0 to 31 dB
    - Resolution: 0.1 dB
    - Default Value: 9.0 dB
    The format of the parameter is 10*"TARSNRM-RMCds"[dB], resulting in
    - Min. Value: 0D
    - Max. Value: 310D
    - Default Value: 5AH

    @note
    - 5AH =90D = 9 dB
    */
    T_HMH_ParaU16 TarsnrmRmcDs;
    /** Target Noise Margin for RMC: TARSNRM-RMCus.
    (Section 7.1.6.2 of G.997.2).
    - Range: 0 to 31 dB
    - Resolution: 0.1 dB
    - Default Value: 9.0 dB
    The format of the parameter is 10*"TARSNRM-RMCus"[dB], resulting in
    - Min. Value: 0D
    - Max. Value: 310D
    - Default Value: 5AH

    @note
    - 5AH =90D = 9 dB
    */
    T_HMH_ParaU16 TarsnrmRmcUs;
    /** Minimum Noise Margin for RMC: MINSNRM-RMCds.
    (Section 7.1.6.3 of G.997.2).
    - Range: 0 to 31 dB
    - Resolution: 0.1 dB
    - Default Value: 60 dB
    The format of the parameter is 10*"MINSNRM-RMCds"[dB], resulting in
    - Min. Value: 0D
    - Max. Value: 310D
    - Default Value: 60D

    @note
    - 3CH =60D = 6 dB
    */
    T_HMH_ParaU16 MinsnrmRmcDs;
    /** Minimum Noise Margin for RMC: MINSNRM-RMCus.
    (Section 7.1.6.4 of G.997.2).
    - Range: 0 to 31 dB
    - Resolution: 0.1 dB
    - Default Value: 60 dB
    The format of the parameter is 10*"MINSNRM-RMCus"[dB], resulting in
    - Min. Value: 0D
    - Max. Value: 310D
    - Default Value: 60D

    @note
    - 3CH =60D = 6 dB
    */
    T_HMH_ParaU16 MinsnrmRmcUs;
   /** Maximum Bitloading for RMC in DS (MAXBL-RMCds).
   (Section 7.1.6.5 of G.997.2).
    - Min. Value: 2
    - Max. Value: 6
    - Default Value: 6
    */
    T_HMH_ParaU16 MaxBlRmcDs;
   /** Maximum Bitloading for RMC in US (MAXBL-RMCus).
   (Section 7.1.6.6 of G.997.2).
    - Min. Value: 2
    - Max. Value: 6
    - Default Value: 6
    */
    T_HMH_ParaU16 MaxBlRmcUs;
} T_HMH_CmdRmcConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_RMC_CONFIGURE_ ACK_RMC_Configure
 *  @{
 */

/** Message ID for ACK_RMC_Configure.  */
#define HMH_ACK_RMC_CONFIGURE 0x8F08u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ADSL_WINDOWING_COEFF_SET_ CMD_ADSL_Windowing_Coeff_Set
 *  @{
 */

/** Message ID for CMD_ADSL_Windowing_Coeff_Set.  */
#define HMH_CMD_ADSL_WINDOWING_COEFF_SET 0x8D0Eu

/** Message properties for CMD_ADSL_Windowing_Coeff_Set.  */
#define HMH_CMD_ADSL_WINDOWING_COEFF_SET_EXTEND (HMH_CMD_ADSL_WINDOWING_COEFF_SET | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** The command configures the windowing for ADSL2+ by setting IFFT windowing
   coefficients in the format of the C-MSG1 message of G.992.5. Only effective
   if "windowing" was enabled. */
typedef struct
{
   /** Windowing Coefficients.
   IFFT windowing coefficients w(0) to w(7) in unsigned Q0.15 format.
   Per default the following the following coefficients are set:

   winCoeff[0]=0F0FH (="w(0)" of G.992.5, C-MSG1)

   winCoeff[1]=1E1EH (="w(1)" of G.992.5, C-MSG1)

   winCoeff[2]=2D2DH (="w(2)". ..

   winCoeff[3]=3C3CH

   winCoeff[4]=4B4BH

   winCoeff[5]=5A5AH

   winCoeff[6]=6969H

   winCoeff[7]=7878H
   */
   T_HMH_ParaU16 WinCoeff[8];
} T_HMH_CmdAdslWindowingCoeffSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ADSL_WINDOWING_COEFF_SET_ ACK_ADSL_Windowing_Coeff_Set
 *  @{
 */

/** Message ID for ACK_ADSL_Windowing_Coeff_Set.  */
#define HMH_ACK_ADSL_WINDOWING_COEFF_SET 0x8D0Eu

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PSD_TX_SET_ CMD_PSD_Tx_Set
 *  @{
 */

/** Message ID for CMD_PSD_Tx_Set.  */
#define HMH_CMD_PSD_TX_SET 0x8823u

/** Message properties for CMD_PSD_Tx_Set.  */
#define HMH_CMD_PSD_TX_SET_EXTEND (HMH_CMD_PSD_TX_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Parameter1: Handshake Control.
   Enable/Disable sending of spectrum bounds parameters in Handshake for Tx direction.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_8823_CMD_PSD_TX_SET_HS_ENABLE_MASK 0x8000u
/** Parameter1: Bit offset of HMH_8823_CMD_PSD_TX_SET_HS_ENABLE_MASK.  */
#define HMH_8823_CMD_PSD_TX_SET_HS_ENABLE_POS 15

/** Configuration of PSD and Power parameters for transmit direction. The message 
    parameters are normally CO-MIB parameters.
    At the CPE it is used to further limit them in case of normal operation
    or for DMTscope tests without handshake and training.
    phases.*/
typedef struct
{
   /** Selector */
   T_HMH_CmdPsdTxSetSel Selector;
   /** Parameter1.
       Bitmap, description starting at @ref HMH_8823_CMD_PSD_TX_SET_HS_ENABLE_MASK
   */
   T_HMH_ParaU16 Parameter1;
   /** Configuration values - see @ref T_HMH_PsdTxSetup.  */
   T_HMH_PsdTxSetup tPsdTxSetup;
} T_HMH_CmdPsdTxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PSD_TX_SET_ ACK_PSD_Tx_Set
 *  @{
 */

/** Message ID for ACK_PSD_Tx_Set.  */
#define HMH_ACK_PSD_TX_SET 0x8823u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PSD_RX_SET_ CMD_PSD_Rx_Set
 *  @{
 */

/** Message ID for CMD_PSD_Rx_Set.  */
#define HMH_CMD_PSD_RX_SET 0x8821u

/** Message properties for CMD_PSD_Rx_Set.  */
#define HMH_CMD_PSD_RX_SET_EXTEND (HMH_CMD_PSD_RX_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Parameter1: Handshake Control.
   Enable/Disable sending of spectrum bounds parameters in Handshake for Rx direction.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8821_SPECBOUNDS_HS_ENABLE_MASK 0x8000u
/** Parameter1: Bit offset of HMH_8821_SPECBOUNDS_HS_ENABLE_MASK.  */
#define HMH_8821_SPECBOUNDS_HS_ENABLE_POS 15
/** Parameter1: Force Configured MaxNomATP.
   If enabled, the parameter MAXNOMATPus is used as maximum nominal ATP independent
   from communication with CPE, i.e. CPEs MaxNomATP gets overruled by the host configuration.
   If disabled, use a MAXNOMATPus dependent on communication with CPE.
   - Default Value: @ref VNX_DISABLE

   @note
   Since ADSL2 Annex L is a submode of ADSL2 Annex A this bit is common for both modes so that
   the last configured value is valid for both modes.
*/
#define HMH_8821_FORCEMAXNOMATP_RX_ENABLE_MASK 0x4000u
/** Parameter1: Bit offset of HMH_8821_FORCEMAXNOMATP_RX_ENABLE_MASK.  */
#define HMH_8821_FORCEMAXNOMATP_RX_ENABLE_POS 14

/** Configuration of PSD and Power parameters for receive direction. */
typedef struct
{
   /** Selector. */
   T_HMH_CmdPsdRxSetSel Selector;
   /** Parameter1.
       Bitmap, description starting at @ref HMH_8821_SPECBOUNDS_HS_ENABLE_MASK
   */
   T_HMH_ParaU16 Parameter1;
   /** PSD setup. */
   T_HMH_PsdRxSetup tPsdRxSetup;
} T_HMH_CmdPsdRxSet;

/** @} */

#define HMH_8821_FORCEMAXNOMATP_INTERNAL_HSM_MASK (0x80)

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PSD_RX_SET_ ACK_PSD_Rx_Set
 *  @{
 */

/** Message ID for ACK_PSD_Rx_Set.  */
#define HMH_ACK_PSD_RX_SET 0x8821u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PSD_BREAKPOINTS_TX_SET_ CMD_PSD_Breakpoints_Tx_Set
 *  @{
 */

/** Message ID for CMD_PSD_Breakpoints_Tx_Set.  */
#define HMH_CMD_PSD_BREAKPOINTS_TX_SET 0x8826u

/** Message properties for CMD_PSD_Breakpoints_Tx_Set.  */
#define HMH_CMD_PSD_BREAKPOINTS_TX_SET_EXTEND (HMH_CMD_PSD_BREAKPOINTS_TX_SET | PROP_FAST | PROP_VDSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Specifies the transmit PSD in transmit direction by means of PSD breakpoints.
    These PSD breakpoints shape the PSD level relative to the MAXNOMPSD.
    (Chapter 7.3.1.2.9 of G.997.1).
    For normal operation, values are set at the XTU-O and transferred to the XTU-R
    in the O-SIGNATURE message.
    Applicable at XTU-R for DMTscope only.
*/
typedef struct
{

    /** Selector */
    T_HMH_CmdPsdBreakpointsTxSetSel Selector;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res;
    /** Psd Breakpoints */
    T_HMH_CmdPsdBreakpointsTxSetSingle tPsdBkPtsTxSet;
} T_HMH_CmdPsdBreakpointsTxSet;



/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PSD_BREAKPOINTS_TX_SET_ ACK_PSD_Breakpoints_Tx_Set
 *  @{
 */

/** Message ID for ACK_PSD_Breakpoints_Tx_Set.  */
#define HMH_ACK_PSD_BREAKPOINTS_TX_SET 0x8826u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PSD_BREAKPOINTS_RX_SET_ CMD_PSD_Breakpoints_Rx_Set
 *  @{
 */

/** Message ID for CMD_PSD_Breakpoints_Rx_Set.  */
#define HMH_CMD_PSD_BREAKPOINTS_RX_SET 0x8828u

/** Message properties for CMD_PSD_Breakpoints_Rx_Set.  */
#define HMH_CMD_PSD_BREAKPOINTS_RX_SET_EXTEND (HMH_CMD_PSD_BREAKPOINTS_RX_SET | PROP_FAST | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Specifies the maximum transmit PSD of the far-end modem (= receive(Rx) direction
    from near-end's perspective) by means of PSD breakpoints. These PSD breakpoints
    shape the PSD level relative to the MAXNOMPSD.
    Values are set at the VTU-O and transferred to the VTU-R in the O-SIGNATURE message.
    See chapter chapter 12.2.4.2.1 in G.993.2 [5].
*/
typedef struct
{

    /** Selector */
    T_HMH_CmdPsdBreakpointsRxSetSel Selector;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res;
    /** Rx psd Breakponits */
    T_HMH_CmdPsdBreakpointsRxSetSingle tPsdBkPtsRxSet;
} T_HMH_CmdPsdBreakpointsRxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PSD_BREAKPOINTS_RX_SET_ ACK_PSD_Breakpoints_Rx_Set
 *  @{
 */

/** Message ID for ACK_PSD_Breakpoints_Rx_Set.  */
#define HMH_ACK_PSD_BREAKPOINTS_RX_SET 0x8828u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_VDSL_UPBOPSD_SET_ CMD_VDSL_UPBOPSD_Set
 *  @{
 */

/** Message ID for CMD_VDSL_UPBOPSD_Set.  */
#define HMH_CMD_VDSL_UPBOPSD_SET 0x882Eu

/** Message properties for CMD_VDSL_UPBOPSD_Set.  */
#define HMH_CMD_VDSL_UPBOPSD_SET_EXTEND (HMH_CMD_VDSL_UPBOPSD_SET | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Specifies the VDSL2 Upstream Power Backoff PSD (UPBOPSDpb) for the 2
    standard cases: the mandatory Reference PSD UPBO method using (a, b) and the
    optional Equalized FEXT UPBO method using (a,b, kl0ref), (Section 7.3.1.2.14 of
    G.997.1).
    The UPBOPSD is used for the calculation of upstream power back-off (UPBO).
    One set of parameters (a, b,kl0ref) is defined per upstream band (except
    US0). Values are set at the VTU-O and transferred to the VTU-R in the
    O-SIGNATURE message (See chapter 12.2.4 in G.993.2 [5]).
*/
typedef struct
{
     /** Number of US Bands.
        Number of Upstream bands excluding US0.
        - Special Value: If set to 0, UPBO is disabled for all US bands.
        - Min. Value: 0D
        - Max. Value: 5D
        - Default Value: 0D
     */
    T_HMH_ParaU16 NumRxBands;
    /** (a,b) UPBO RxRef2 PSD Descriptor.
    Descriptor for the upstream power back-off Receive Reference PSD definition
    consisting of 2 parameters (a, b) (Section 7.3.1.2.14 of G.997.1)
    Coding rule for the receive reference PSD level is:

    RxRef2PSDus[dBm/Hz]= -a[dBm/Hz] - b[dBm/Hz] * f[MHz]*exp(0.5)
 
    Special Value: (a,b)= (4000, 0) is indicating that UPBO shall not be
    applied for this band. (a=4000 corresponds to 40 dBm/Hz)

    @note
    -# Example 1: For a flat RxRef2PSDus of -50 dBm/Hz in the band a=50 dBm/Hz,
    which would be coded as decimal 5000. (b=0)
    -# Example2 : a=6000= 60 dBm/Hz, b=200= 2dBm/Hz, f= 9 MHz results in
    RxRef2PSDus= (-60 -2*3 =) -66 dBm/Hz at that frequency.
    */
    T_HMH_VnxRxRef2Psd ABSet[5];
    /** Reserved.

    @note
    Kept for backwards compatibility with Vinax, where the CMV could carry 8
    bands.
    */
    T_HMH_ParaU16 Res0[6];
    /** KL0REF per Band.
    UPBO reference electrical length per band (UPBOKLREF-pb)

    (Section 7.3.1.2.14 of G.997.1)

    The parameters are used (together with a,b) to compute the upstream power
    back-off for each upstream band except US0 for the optional Equalized FEXT
    UPBO method. (see Section 7.2.1.3.2 of G.993.2 Amd 2)
    The value ranges from 1.8 to 63.5 dB in steps of 0.1 dB with special value 0.
    In case of the special value 0 for a band, the UPBO PSD is calculated
    according to the Reference PSD UPBO method using the parameters (a,b)
    contained above.
    - Min. Value: 18D
    - Max. Value: 635D
    - Special Value: 0; UPBO mask for this band calculated as for the UPBO standard method
    
    Default values: 
    - US1: 237 (corresponding to 23.7 dB)
    - US2: 118 (corresponding to 11.8 dB)
    - USx with x>=3: 0
    */
    T_HMH_ParaU16 Kl0Ref[5];
} T_HMH_CmdVdslUpbopsdSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_VDSL_UPBOPSD_SET_ ACK_VDSL_UPBOPSD_Set
 *  @{
 */

/** Message ID for ACK_VDSL_UPBOPSD_Set.  */
#define HMH_ACK_VDSL_UPBOPSD_SET 0x882Eu

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_FAST_UPBOPSD_SET_ CMD_FAST_UPBOPSD_Set
*  @{
*/

/** Message ID for CMD_FAST_UPBOPSD_Set.  */
#define HMH_CMD_FAST_UPBOPSD_SET 0x8F04u

/** Message properties for CMD_FAST_UPBOPSD_Set.  */
#define HMH_CMD_FAST_UPBOPSD_SET_EXTEND (HMH_CMD_FAST_UPBOPSD_SET | PROP_FAST | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Specifies the G.FAST Upstream Power Backoff PSD (UPBOPSD), (Section 7.1.2.9-11 of
G.997.2).
The UPBOPSD is used for the calculation of upstream power back-off (UPBO).
Values are set at the VTU-O and transferred to the VTU-R in the
O-SIGNATURE message (See chapter 12.3.3.2.1 in G.9701).
*/
typedef struct
{
    /** Number of US Bands.
    Number of Upstream bands excluding US0.
    - Special Value: If set to 0, UPBO is disabled.
    - Min. Value: 0D
    - Max. Value: 1D
    - Default Value: 0D
    */
    T_HMH_ParaU16 NumRxBands;
    /** (a,b) UPBO RxRef2 PSD Descriptor.
    Descriptor for the upstream power back-off Receive Reference PSD definition
    consisting of 2 parameters (a, b) (Section 7.1.2.10 of G.997.2)
    Coding rule for the receive reference PSD level is:

    RxRef2PSDus[dBm/Hz]= -a[dBm/Hz] - b[dBm/Hz] * f[MHz]*exp(0.5)
    - Special Value: (a, b) = (4000, 0) is indicating that UPBO shall not be
    applied for this band. (a=4000 corresponds to 40 dBm/Hz)

    @note
    -# Example 1: For a flat RxRef2PSDus of -50 dBm/Hz in the band a=50 dBm/Hz,
    which would be coded as decimal 5000. (b=0)
    -# Example2 : a=6000= 60 dBm/Hz, b=200= 2dBm/Hz, f= 9 MHz results in
    RxRef2PSDus= (-60 -2*3 =) -66 dBm/Hz at that frequency.
    */
    T_HMH_VnxRxRef2Psd ABSet;
    /** KL0REF.
    UPBO reference electrical length (UPBOKLREF)

    (Section 7.1.2.13  of G.997.2)

    The parameters is used (together with a,b) to compute the upstream power
    back-off.

    The range is 0 (special value) and from 1.8 to 25.5 dB in steps of
    0.1 dB (18 to 255).
    - Min. Value: 18D
    - Max. Value: 255D
    - Special Value: 0
    - Default values: 0
    */
    T_HMH_ParaU16 Kl0Ref;
} T_HMH_CmdFastUpbopsdSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_FAST_UPBOPSD_SET_ ACK_FAST_UPBOPSD_Set
*  @{
*/

/** Message ID for ACK_FAST_UPBOPSD_Set.  */
#define HMH_ACK_FAST_UPBOPSD_SET 0x8F04u

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PBO_CONTROL_ CMD_PBO_Control
 *  @{
 */

/** Message ID for CMD_PBO_Control.  */
#define HMH_CMD_PBO_CONTROL 0x8834u

/** Message properties for CMD_PBO_Control.  */
#define HMH_CMD_PBO_CONTROL_EXTEND (HMH_CMD_PBO_CONTROL | PROP_FAST | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Parameter0: UPBO Violation EVT.
    Enables the generation of autonomous UPBO violation Events.
    Effective only if the UPBO check is enabled by @ref HMH_8834_UPBO_CHECK_MASK
    and the action selected with @ref HMH_8834_UPBO_FAIL_ACTION_MASK is different
    from "Shutdown" (=0).
    UPBO check was enabled with
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8834_UPBO_WARNING_MASK 0x0020
/** Bit offset of HMH_8834_UPBO_WARNING_MASK.  */
#define HMH_8834_UPBO_WARNING_POS 5

/** Parameter0: UPBO Fail Action.
   Selects the action to be performed when the xTU-O detects that the
   xTU-R did not apply UPBO in the correct way.
   Effective only if the UPBO check is enabled by @ref HMH_8834_UPBO_CHECK_MASK.
   - 0: Shutdown: No link is established but FAIL state is entered and a corresponding
        failure code is reported to the host.
   - 1: Passive: The UPBO violation is only reported with an autonomous message
        EVT_PSD_Warning_Get and the link initialization proceeds to Showtime.
   - 2: For future use! \n
        ("Force the line to use US0 band only, report the UPBO violation with an
        autonomous message EVT_PSD_Warning_Get and proceed to Showtime.")
   - Default Value: 0
*/
#define HMH_8834_UPBO_FAIL_ACTION_MASK 0x0018u
/** Bit offset of HMH_8834_UPBO_FAIL_ACTION_MASK.  */
#define HMH_8834_UPBO_FAIL_ACTION_POS 3

/** Parameter0: UPBO Verification Enable.
    Enables/Disables at the xTU-O a verification of the UPBO PSD received from
    the VTU_R to check if the xTU-R applies UPBO in the correct way. If not, the
    performed action according to the selected UPBO Fail Action is taken
    (s. @ref HMH_8834_UPBO_FAIL_ACTION_MASK).
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8834_UPBO_CHECK_MASK 0x0004u
/** Bit offset of HMH_8834_UPBO_CHECK_MASK.  */
#define HMH_8834_UPBO_CHECK_POS 2
/** Parameter0: UPBO Boost Mode Enable (VDSL only).
    If disabled, the UPBO standard mode is used with the LOSS function according
    to  7.3.1.2.14 of G.997.1.
    If enabled, the Equalized FEXT UPBO method is applied.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8834_UPBO_BOOST_MASK 0x0002u
/** Bit offset of HMH_8834_UPBO_BOOST_MASK.  */
#define HMH_8834_UPBO_BOOST_POS 1
/** Parameter0: Force CO-MIB Electrical Loop Length.
    Force CO-MIB electrical loop length as configured with the following UPBOKL
    parameter.
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8834_UPBOKO_MASK 0x0001u
/** Bit offset of HMH_8834_UPBOKO_MASK.  */
#define HMH_8834_UPBOKO_POS 0

/** Controls the Upstream Power Back-Off (UPBO) mode of operation.
    VDSL: \n
    There are 2 UPBO main modes: the "normal" mode which is the "Reference PSD
    UPBO method from 7.3.1.2.14 of G997.1 and a "boost" mode (the optional
    "Equalized FEXT UPBO method" standardized in G.993.2 Amd 2).

    @note
    -# Equalized FEXT UPBO method: In addition to (a,b) the kl0ref parameters (all
    configured with @ref _MSG_CMD_VDSL_UPBOPSD_SET_) are transmitted in
    O-Signature.
    -# HMH_8834_UPBO_BOOST_MASK and HMH_8834_UPBOKO_MASK cannot be set at the
       same time.

    G.FAST: \n
    Support of the Equalized FEXT method is mandatory. If it is actually used
    is only controlled by the UPBO PSD's kl0_ref values configured with @ref _MSG_CMD_FAST_UPBOPSD_SET_)
    (special value "0" correponds to "normal" mode.)
*/
typedef struct
{
    /** Parameter0.
        Bitmap, description starting at @ref HMH_8834_UPBO_WARNING_MASK.
    */
    T_HMH_ParaU16 Parameter0;
    /** UPBOKL. 
    Forced Electrical Length from CO-MIB.
    
    (Sections 7.3.1.2.14 of G.997.1 and 7.1.2.11 of G.997.2).
    Only valid if UPBOKO is enabled.
    - Default Value: 0H
    */
    T_HMH_ParaU16 Upbokl;
    /** UPBO Check Sensitivity.
    Configures the tolerance for the UPBO check. Effective only if "UPBOCheck" is
    enabled. The FW's UPBO check passes, if MREFPSDus(f) <= (UPBOPSD(f) +
    Sensitivity).
    - Resolution: 0.1 dB
    - Range: (-128 to +127); (-12.8 dB to +12.7 dB).
    - Default Value: 5D

    @note
    -# MREFPSDus is received from the CPE, UPBOPSD is calculated by the CO based on
    the electrical length kl0_final which it transmits with O-UPDATE.
    -# The negative values can be used to test the UPBO check feature by forcing
    thus the test to fail.
    */
    T_HMH_ParaS16 Sensitivity;
} T_HMH_CmdPboControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PBO_CONTROL_ ACK_PBO_Control
 *  @{
 */

/** Message ID for ACK_PBO_Control.  */
#define HMH_ACK_PBO_CONTROL 0x8834u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_KL0_DELTA_SET_ CMD_Kl0_Delta_Set
 *  @{
 */

/** Message ID for CMD_Kl0_Delta_Set. */
#define HMH_CMD_KL0_DELTA_SET 0x8829u

/** Message properties for CMD_Kl0_Delta_Set. */
#define HMH_CMD_KL0_DELTA_SET_EXTEND (HMH_CMD_KL0_DELTA_SET | PROP_FAST | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures an offset value for the electrical length kl0. */
typedef struct
{
    /** KL0 Offset.
    Offset for the electrical length kl0.
    - Default Value: 0 dB
    - Range: -5 to +5 dB
    - Resolution: 0.1 dB
    The format of the parameter is 10*Offset[dB], resulting in
    - Default Value: 0D
    - Min. Value: 0H
    - Max. Value: FFCEH

    @note
    FFCE H  = -50 D  = -5dB
    */
    T_HMH_ParaU16 Kl0Offset;
} T_HMH_CmdKl0DeltaSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_KL0_DELTA_SET_ ACK_Kl0_Delta_Set
 *  @{
 */

/** Message ID for ACK_Kl0_Delta_Set.  */
#define HMH_ACK_KL0_DELTA_SET 0x8829u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PBO_AELEM_CONFIGURE_ CMD_PBO_AELEM_Configure
 *  @{
 */

/** Message ID for CMD_PBO_AELEM_Configure.  */
#define HMH_CMD_PBO_AELEM_CONFIGURE 0x8831u

/** Message properties for CMD_PBO_AELEM_Configure.  */
#define HMH_CMD_PBO_AELEM_CONFIGURE_EXTEND (HMH_CMD_PBO_AELEM_CONFIGURE | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures specific Upstream Power Back-Off (UPBO) parameters required for
the Alternative Electrical Length Estimation Method (AELEM).
*/
typedef struct
{
    /** AELE-MODE.
    (Chapter 7.2.1.3.2.1.2 of G.993.2) \n
    Selects the UPBO electrical length estimation mode for the alternative
    electrical length estimation method (ELE-M1). Valid values are 0, 1, 2, 3;
    where 0 corresponds to the default electrical length estimation method (ELE-M0).
    - Min. Value: 0
    - Max. Value: 3
    - Default Value: 0
    */
    T_HMH_ParaU16 AeleMode;
    /** RXTHRSHDS.
    UPBO downstream CPE receiver signal level threshold. Only one value for all
    bands. The value is mapped into O-SIGNATURE, parameter RXTHRSHDS.
    This parameter represents  an offset from -100 dBm/Hz, and ranges from -64 dB
    to 0 dB in steps of 1 dB.
    - Default value -130 dBm/Hz
    Coding rule: RXTHRSHDS = (-100 + RxThreshDs) [dBm/Hz]
    - Min. Value: -64
    - Max. Value: 0
    - Default Value: -30
    */
    T_HMH_ParaS16 RxThreshDs;
    /** RXTHRSHUS.
    UPBO upstream CO receiver signal level threshold. Only one value for all bands.
    This parameter represents  an offset from -100 dBm/Hz, and ranges from -64 dB
    to 0 dB in steps of 1 dB.
    - Default value -115 dBm/Hz
    Coding rule: RXTHRSHUS = (-100 + RxThreshUs) [dBm/Hz]
    - Min. Value: -64
    - Max. Value: 0
    - Default Value: -15
    */
    T_HMH_ParaS16 RxThreshUs;
    /** UPBOELMT.
    UPBO electrical length minimum threshold (UPBOELMT). \n
    (Chapter 7.3.1.2.14.a.6 of G.997.1 [12]) \n
    It is used in the alternative electrical length estimation method (ELE-M1)
    (see chapter 7.2.1.3.2.2 of G.993.2).
    - Range: 0 to 25 percent in 1 percent steps.
    - Min. Value: 0D
    - Max. Value: 25D
    - Default Value: 10D

    @note:
    -# The value is communicated in O-SIGNATURE to the CPE if it indicated to
    support it in Handshake.
    -# Inconsistency between the ITU standards!: G.997.1 range is 0 to 15 percent,
    G.993.2 is using a 4-bits unsigned integer in percent, but adding a note that
    "10" is the only valid value so far.
    */
    T_HMH_ParaU16 UpboElmt;
    /** Kl0 FORCED per Band.
    Per-upstream-band kl0 in case of forced kl0, which is to be configured
    regardless of any estimate. One value for each upstream band except US0.
    "In case of forced kl0" means the operator set UPBOKLF ("Force CO-MIB
    electrical length", chapter 7.3.1.2.14 of G.997.1) by enabling
    @ref HMH_8834_UPBOKO_MASK with @ref _MSG_CMD_PBO_CONTROL_.
    */
    T_HMH_ParaU16 kl0OverridePb[4];
} T_HMH_CmdPboAelemConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PBO_AELEM_CONFIGURE_ ACK_PBO_AELEM_Configure
 *  @{
 */

/** Message ID for ACK_PBO_AELEM_Configure.  */
#define HMH_ACK_PBO_AELEM_CONFIGURE 0x8831u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_NOISE_MARGIN_SET_ CMD_Noise_Margin_Set
 *  @{
 */

/** Message ID for CMD_Noise_Margin_Set.  */
#define HMH_CMD_NOISE_MARGIN_SET 0x8822u

/** Message properties for CMD_Noise_Margin_Set.  */
#define HMH_CMD_NOISE_MARGIN_SET_EXTEND (HMH_CMD_NOISE_MARGIN_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configuration of noise margin parameters. */
typedef struct
{
    /** Selector */
    T_HMH_CmdNoiseMarginSetSel Selector;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res;
    /** Noise margin settings */
    T_HMH_CmdNoiseMarginSetSingle tNoiseMarginSetting;
} T_HMH_CmdNoiseMarginSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_NOISE_MARGIN_SET_ ACK_Noise_Margin_Set
 *  @{
 */

/** Message ID for ACK_Noise_Margin_Set.  */
#define HMH_ACK_NOISE_MARGIN_SET 0x8822u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_TSSI_TX_ADSL_SET_ CMD_Tssi_Tx_ADSL_Set
 *  @{
 */

/** Message ID for CMD_Tssi_Tx_ADSL_Set.  */
#define HMH_CMD_TSSI_TX_ADSL_SET 0x8D04u

/** Message properties for CMD_Tssi_Tx_ADSL_Set.  */
#define HMH_CMD_TSSI_TX_ADSL_SET_EXTEND (HMH_CMD_TSSI_TX_ADSL_SET | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Parameter1: Handshake Control.
    Enable/Disable sending of tssi's in Handshake.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8D04_CMD_TSSI_TX_ADSL_SET_HS_ENABLE_MASK 0x8000u
/** Parameter1: Bit offset of HMH_8D04_CMD_TSSI_TX_ADSL_SET_HS_ENABLE_MASK.  */
#define HMH_8D04_CMD_TSSI_TX_ADSL_SET_HS_ENABLE_POS 15

/** Sets the TSSI breakpoints for PSD shaping in ADSL2/2+ for the transmit
    direction.
    At CPE the message is only for DMTscope (transition to modem state TEST),
    not normal operation!

    @note
    Not applicable in ADSL1.
*/
typedef struct
{
    /** Selector. */
    T_HMH_CmdTssiTxAdslSetSel Selector;
    /** Parameter1.
        Bitmap parameter starting at @ref HMH_8D04_CMD_TSSI_TX_ADSL_SET_HS_ENABLE_MASK
    */
    T_HMH_ParaU16 Parameter1;
    /** Configuration parameters. */
    T_HMH_CmdTssiTxAdslSetSingle tConfig;
} T_HMH_CmdTssiTxAdslSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_TSSI_TX_ADSL_SET_ ACK_Tssi_Tx_ADSL_Set
 *  @{
 */

/** Message ID for ACK_Tssi_Tx_ADSL_Set.  */
#define HMH_ACK_TSSI_TX_ADSL_SET 0x8D04u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_TSSI_RX_ADSL_SET_ CMD_Tssi_Rx_ADSL_Set
 *  @{
 */

/** Message ID for CMD_Tssi_Rx_ADSL_Set.  */
#define HMH_CMD_TSSI_RX_ADSL_SET 0x8D05u

/** Message properties for CMD_Tssi_Rx_ADSL_Set.  */
#define HMH_CMD_TSSI_RX_ADSL_SET_EXTEND (HMH_CMD_TSSI_RX_ADSL_SET | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Parameter1: Handshake Control.
    Enable/Disable sending of tssi's in Handshake.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8D05_CMD_TSSI_RX_ADSL_SET_HS_ENABLE_MASK 0x8000u
/** Parameter1: Bit offset of HMH_8D05_CMD_TSSI_RX_ADSL_SET_HS_ENABLE_MASK.  */
#define HMH_8D05_CMD_TSSI_RX_ADSL_SET_HS_ENABLE_POS 15

/** Sets the TSSI breakpoints for ADSL2/2+ in receive direction.They are used
for RFI notching/carrier masking only.
@note
- Not applicable in ADSL1.
*/
typedef struct
{
   /** Selector */
   T_HMH_CmdTssiRxAdslSetSel Selector;
   /** Parameter1.  */
   T_HMH_ParaU16 Parameter1;
   /** Configuration parameters. */
   T_HMH_CmdTssiRxAdslSetSingle tConfig;
} T_HMH_CmdTssiRxAdslSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_TSSI_RX_ADSL_SET_ ACK_Tssi_Rx_ADSL_Set
 *  @{
 */

/** Message ID for ACK_Tssi_Rx_ADSL_Set.  */
#define HMH_ACK_TSSI_RX_ADSL_SET 0x8D05u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ADSL_MASK_RX_SELECT_ CMD_ADSL_Mask_Rx_Select
 *  @{
 */

/** Message ID for CMD_ADSL_Mask_Rx_Select.  */
#define HMH_CMD_ADSL_MASK_RX_SELECT 0x8D12u

/** Message properties for CMD_ADSL_Mask_Rx_Select.  */
#define HMH_CMD_ADSL_MASK_RX_SELECT_EXTEND (HMH_CMD_ADSL_MASK_RX_SELECT | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Mask: G.992.3/5 Upstream Mask 9.
   Selection of US Mask 9 (M: EU-64, J: ADLU-64)
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_8D12_MASK9_MASK 0x0100u
/** Mask: Bit offset of HMH_8D12_MASK9_MASK.  */
#define HMH_8D12_MASK9_POS 8
/** Mask: G.992.3/5 Upstream Mask 8.
   Selection of US Mask 8 (M: EU-60, J: ADLU-60)
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8D12_MASK8_MASK 0x0080u
/** Mask: Bit offset of HMH_8D12_MASK8_MASK.  */
#define HMH_8D12_MASK8_POS 7
/** Mask: G.992.3/5 Upstream Mask 7.
   Selection of US Mask 7 (M: EU-56, J: ADLU-56)
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8D12_MASK7_MASK 0x0040u
/** Mask: Bit offset of HMH_8D12_MASK7_MASK.  */
#define HMH_8D12_MASK7_POS 6
/** Mask: G.992.3/5 Upstream Mask 6.
   Selection of US Mask 6 ( M: EU-52, J: ADLU-52)
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8D12_MASK6_MASK 0x0020u
/** Mask: Bit offset of HMH_8D12_MASK6_MASK.  */
#define HMH_8D12_MASK6_POS 5
/** Mask: G.992.3/5 Upstream Mask 5.
   Selection of US Mask 5 (M: EU-48, J: ADLU-48)
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8D12_MASK5_MASK 0x0010u
/** Mask: Bit offset of HMH_8D12_MASK5_MASK.  */
#define HMH_8D12_MASK5_POS 4
/** Mask: G.992.3/5 Upstream Mask 4.
   Selection of US Mask 4 (M: EU-44, J: ADLU-44)
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8D12_MASK4_MASK 0x0008u
/** Mask: Bit offset of HMH_8D12_MASK4_MASK.  */
#define HMH_8D12_MASK4_POS 3
/** Mask: G.992.3/5 Upstream Mask 3.
   Selection of US Mask 3 (M: EU-40, J: ADLU-40)
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8D12_MASK3_MASK 0x0004u
/** Mask: Bit offset of HMH_8D12_MASK3_MASK.  */
#define HMH_8D12_MASK3_POS 2
/** Mask: G.992.3/5 Upstream Mask 2.
   Selection of US Mask 2 (M: EU-36, J: ADLU-36)
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8D12_MASK2_MASK 0x0002u
/** Mask: Bit offset of HMH_8D12_MASK2_MASK.  */
#define HMH_8D12_MASK2_POS 1
/** Mask: G.992.3/5 Upstream Mask 1.
   Selection of US Mask 1 (M: EU-32, J: ADLU-32)
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8D12_MASK1_MASK 0x0001u
/** Mask: Bit offset of HMH_8D12_MASK1_MASK.  */
#define HMH_8D12_MASK1_POS 0
/** Selects the ADSL upstream masks for Annexes M and J.  To be applied only if
   one of these G.992.3/5 Annexes are assigned a priority in
   CMD_MultimodePrioSet. A selected US PSD mask cannot be additionally shaped
   with CMD_ADSL_PSD_Shape_US_Set (otherwise the mask selection is ignored and
   only the shaping is effective.) RFI notching and carrier masking can be done. */

typedef struct
{
   /** Selector. */
   T_HMH_CmdAdslMaskRxSelectSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** US Mask Bitmap.
       Bit description starting at @ref HMH_8D12_MASK9_MASK. */
   T_HMH_ParaU16 Mask;
} T_HMH_CmdAdslMaskUsSelect;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ADSL_MASK_RX_SELECT_ ACK_ADSL_Mask_Rx_Select
 *  @{
 */

/** Message ID for ACK_ADSL_Mask_Rx_Select.  */
#define HMH_ACK_ADSL_MASK_RX_SELECT 0x8D12u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ADSL_PSD_SHAPE_RX_SET_ CMD_ADSL_PSD_Shape_Rx_Set
 *  @{
 */

/** Message ID for CMD_ADSL_PSD_Shape_Rx_Set.  */
#define HMH_CMD_ADSL_PSD_SHAPE_RX_SET 0x8D13u

/** Message properties for CMD_ADSL_PSD_Shape_Rx_Set.  */
#define HMH_CMD_ADSL_PSD_SHAPE_RX_SET_EXTEND (HMH_CMD_ADSL_PSD_SHAPE_RX_SET | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Specifies the transmit PSD mask for the receive direction in ADSL2/2+ annexes
   M and J by means of breakpoints. Values are set at the CO and transferred to
   the CPE during the G.994.1 handshake phase (CL message with Submode_PSD_Shape
   parameter block), the CPE then derives its tssi's accordingly.
   (Section 7.3.1.2.12 of G.997.1 [12] and J.3.4.3 of G.992.3 [2].)

   <b>Attention: US PSD shaping (with this message) and US PSD mask selection
   (CMD_ADSL_Mask_Rx_Select) cannot be used simultaneously. If US PSD shaping is
   enabled, only this is effective. </b>
*/

typedef struct
{
   /** Selector. */
   T_HMH_CmdAdslPsdShapeRxSetSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** Configuration parameters. */
   T_HMH_CmdAdslPsdShapeRxSetSingle tConfig;
} T_HMH_CmdAdslPsdShapeRxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ADSL_PSD_SHAPE_RX_SET_ ACK_ADSL_PSD_Shape_Rx_Set
 *  @{
 */

/** Message ID for ACK_ADSL_PSD_Shape_Rx_Set.  */
#define HMH_ACK_ADSL_PSD_SHAPE_RX_SET 0x8D13u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ADSL_CAR_MASK_TX_SET_ CMD_ADSL_Car_Mask_Tx_Set
 *  @{
 */

/** Message ID for CMD_ADSL_Car_Mask_Tx_Set.  */
#define HMH_CMD_ADSL_CAR_MASK_TX_SET 0x8D02u

/** Message properties for CMD_ADSL_Car_Mask_Tx_Set.  */
#define HMH_CMD_ADSL_CAR_MASK_TX_SET_EXTEND (HMH_CMD_ADSL_CAR_MASK_TX_SET | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** This configures the ADSL carrier mask per tone for the transmit direction.
   The carrier masking must be applied after TSSI configuration with
   @ref _MSG_CMD_TSSI_TX_ADSL_SET_, because it is meant for masking, i.e. switching off
   carriers but not for switching on carriers which are suppressed via the TSSI
   breakpoints.
   The message has a fix length to support all ADSL modes, in ADSL and ADSL2 the
   values for the subcarrier indices >255 are unused ("Don't care").
   At CPE the message is only for DMTscope (transition to modem state TEST),
   not normal operation!

*/
typedef struct
{
   /** Carrier Mask Bitfield.
   Each bit in this bitfield represents one tone out of the 512 tones for ADSL.
   The first parameter represents tone 0 to 15. Tone 0 of the first parameter
   represents DC and is at the least significant bit position (Bit 0). The last
   parameter represents tone 496 to 511. A "1" in each bit position indicates
   that the corresponding tone is enabled (Default). "0" indicates that the tone
   is disabled.
   - Default Value: 0xFFFF
   */
   T_HMH_ParaU16 Mask[32];
} T_HMH_CmdAdslCarMaskTxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ADSL_CAR_MASK_TX_SET_ ACK_ADSL_Car_Mask_Tx_Set
 *  @{
 */

/** Message ID for ACK_ADSL_Car_Mask_Tx_Set.  */
#define HMH_ACK_ADSL_CAR_MASK_TX_SET 0x8D02u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ADSL_CAR_MASK_RX_SET_ CMD_ADSL_Car_Mask_Rx_Set
 *  @{
 */

/** Message ID for CMD_ADSL_Car_Mask_Rx_Set.  */
#define HMH_CMD_ADSL_CAR_MASK_RX_SET 0x8D03u

/** Message properties for CMD_ADSL_Car_Mask_Rx_Set.  */
#define HMH_CMD_ADSL_CAR_MASK_RX_SET_EXTEND (HMH_CMD_ADSL_CAR_MASK_RX_SET | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** This configures the ADSL carrier mask per tone for the receive direction.
   The carrier masking must be applied after TSSI configuration with
   @ref _MSG_CMD_TSSI_RX_ADSL_SET_, because it is meant for masking, i.e. switching
   off carriers but not for switching them on if suppressed via the TSSI breakpoints. */
typedef struct
{
   /** Carrier Mask Bitfield.
   Each bit in this bitfield represents one tone out of the 64 tones for ADSL
   upstream. The first parameter represents tone 0 to 15. Tone 0 of the first
   parameter represents DC and is at the least significant bit position (Bit 0).
   The last parameter represents tone 48 to 63. A 0B in the bitfield indicates
   that the tone is disabled. 1B in the bitfield indicates that the tone is
   enabled.
   - Default Value: 0xFFFF
   */
   T_HMH_ParaU16 Mask[4];
} T_HMH_CmdAdslCarMaskRxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ADSL_CAR_MASK_RX_SET_ ACK_ADSL_Car_Mask_Rx_Set
 *  @{
 */

/** Message ID for ACK_ADSL_Car_Mask_Rx_Set.  */
#define HMH_ACK_ADSL_CAR_MASK_RX_SET 0x8D03u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_VDSL2_CAR_MASK_SET_ CMD_VDSL2_Car_Mask_Set
 *  @{
 */

/** Message ID for CMD_VDSL2_Car_Mask_Set. */
#define HMH_CMD_VDSL2_CAR_MASK_SET 0x884Du

/** Message properties for CMD_VDSL2_Car_Mask_Set. */
#define HMH_CMD_VDSL2_CAR_MASK_SET_EXTEND (HMH_CMD_VDSL2_CAR_MASK_SET | PROP_VDSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE | PROP_TEST)

/** NumOfBands: Number of Bands.
   The default value 0 means no carrier masking.
   - Min. Value: 0D
   - Max. Value: 32D
   - Default Value: 0D
*/
#define HMH_NUM_BANDS_MASK 0x00FFu
/** NumOfBands: Bit offset of HMH_NUM_BANDS_MASK   */
#define HMH_NUM_BANDS_POS 0

/** The VDSL2-CARMASK contains the NOT masked subcarriers as one or more
   frequency bands. Each band is represented by start and stop subcarrier
   indices. The valid range of subcarrier indices specifying the VDSL2-CARMASK
   is from 0 to at least the index of the highest allowed subcarrier in both
   transmission directions among all profiles enabled.
   VDSL2-CARMASK includes both directions. Up to 32 bands may be specified.
   Other subcarriers shall be masked. (Chapter 7.3.1.2.8 of G.997.1 [12]).
   Per default carrier masking is off, which is the case if the number of
   carrier masking bands is set to 0.
   At xTU-R the message is only for DMTscope (modem state TEST), not normal operation!

   @note
   -# VDSL2-CARMASK includes both directions, but a CARMASK band shall not overlap
   US and DS, meaning not go beyond the "normal" band borders configured by
   CMD_BandControl_DS_Set and CMD_BandControl_US_Set, which are separated per
   direction.
   -# Due to the inverse logic you have to configure the whole bandplan even if
   only one band shall be masked out.
*/
typedef struct
{
   /** Number of VDSL2-CARMASK Bands. */
   T_HMH_ParaU16 NumOfBands;
   /** Band Descriptor .
   Band Descriptor for VDSL2-CARMASK band consisting of the first and the last
   tone index of the band. The bands are to be set in an ordered sequence with
   increasing tone indices.
   */
   T_HMH_VnxToneIndex Band[32];
} T_HMH_CmdVdsl2CarMaskSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_VDSL2_CAR_MASK_SET_ ACK_VDSL2_Car_Mask_Set
 *  @{
 */

/** Message ID for ACK_VDSL2_Car_Mask_Set. */
#define HMH_ACK_VDSL2_CAR_MASK_SET 0x884Du

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_FAST_CAR_MASK_TX_SET_ CMD_FAST_Car_Mask_Tx_Set
 *  @{
 */

/** Message ID for CMD_FAST_Car_Mask_Tx_Set.  */
#define HMH_CMD_FAST_CAR_MASK_TX_SET 0x8F02u

/** Message properties for CMD_FAST_Car_Mask_Tx_Set.
    @since
    At xTU-R only for DMTscope (modem state TEST)!
 */
#define HMH_CMD_FAST_CAR_MASK_TX_SET_EXTEND (HMH_CMD_FAST_CAR_MASK_TX_SET | PROP_FAST | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE | PROP_TEST)

/** This message configures the NOT masked subcarriers as one or more frequency
    bands. This is inverse to the MIB parameter CARMASKds in chapter 7.1.2.3 of
    G.997.2 (which uses the masked carriers) but in line with what's used for
    the SUPPORTEDCARRIERSET). Each band is represented by start and stop subcarrier
    indices. The valid range of subcarrier indices is from 0 to at least the
    index of the highest allowed subcarrier in transmit directions (downstream here)
    among all profiles enabled. \n
    All subcarriers outside of the configured bands shall be masked off (no
    transmit power). Per default carrier masking is off, which is the case
    if the number of carrier masking bands is set to 0.

    At xTU-R the message is only for DMTscope, not normal operation!

    @note
    -# Due to the inverse logic you have to configure the whole bandplan even if
    only one band shall be masked out.
*/
typedef struct
{
  /** Number of CARMASK Bands.
   The default value 0 means no carrier masking.
   - Min. Value: 0D
   - Max. Value: 32D
   - Default Value: 0D
*/
   T_HMH_ParaU16 NumOfBands;
   /** Band Descriptor .
   Band Descriptor for CARMASK band consisting of the first and the last
   tone index of the band. The bands are to be set in an ordered sequence with
   increasing tone indices.
   */
   T_HMH_VnxToneIndex Band[32];
} T_HMH_CmdFastCarMaskTxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_FAST_CAR_MASK_TX_SET_ ACK_FAST_Car_Mask_Tx_Set
 *  @{
 */

/** Message ID for ACK_FAST_Car_Mask_Tx_Set.  */
#define HMH_ACK_FAST_CAR_MASK_TX_SET 0x8F02u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_FAST_CAR_MASK_RX_SET_ CMD_FAST_Car_Mask_Rx_Set
 *  @{
 */

/** Message ID for CMD_FAST_Car_Mask_Rx_Set.  */
#define HMH_CMD_FAST_CAR_MASK_RX_SET 0x8F03u

/** Message properties for CMD_FAST_Car_Mask_Rx_Set.  */
#define HMH_CMD_FAST_CAR_MASK_RX_SET_EXTEND (HMH_CMD_FAST_CAR_MASK_RX_SET | PROP_FAST | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** This message configures the NOT masked subcarriers as one or more frequency
    bands. This is inverse to the MIB parameter CARMASKds in chapter 7.1.2.4 of
    G.997.2 (which uses the masked carriers) but in line with what's used for
    the SUPPORTEDCARRIERSET). Each band is represented by start and stop subcarrier
    indices. The valid range of subcarrier indices is from 0 to at least the
    index of the highest allowed subcarrier in receive direction (upstream here)
    among all profiles enabled. \n
    All subcarriers outside of the configured bands shall be masked off (no
    transmit power). Per default carrier masking is off, which is the case
    if the number of carrier masking bands is set to 0.

    @note   Due to the inverse logic you have to configure the whole bandplan even if
            only one band shall be masked out.
*/
typedef struct
{
  /** Number of CARMASK Bands.
   The default value 0 means no carrier masking.
   - Min. Value: 0D
   - Max. Value: 32D
   - Default Value: 0D
*/
   T_HMH_ParaU16 NumOfBands;
   /** Band Descriptor .
   Band Descriptor for CARMASK band consisting of the first and the last
   tone index of the band. The bands are to be set in an ordered sequence with
   increasing tone indices.
   */
   T_HMH_VnxToneIndex Band[32];
} T_HMH_CmdFastCarMaskRxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_FAST_CAR_MASK_RX_SET_ ACK_FAST_Car_Mask_Rx_Set
 *  @{
 */

/** Message ID for ACK_FAST_Car_Mask_Rx_Set.  */
#define HMH_ACK_FAST_CAR_MASK_RX_SET 0x8F03u

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ADSL_PCB_TX_SET_ CMD_ADSL_PCB_Tx_Set
 *  @{
 */

/** Message ID for CMD_ADSL_PCB_Tx_Set.  */
#define HMH_CMD_ADSL_PCB_TX_SET 0x8D00u

/** Message properties for CMD_ADSL_PCB_Tx_Set.  */
#define HMH_CMD_ADSL_PCB_TX_SET_EXTEND (HMH_CMD_ADSL_PCB_TX_SET | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** This configures the ADSL power cutback in transmit direction for the different
    ADSL flavours.

    @note
    Since configured at the CO side, the ranges and default values of all parameters
    refer to downstream as transmit direction.
*/
typedef struct
{
   /** Default Minimum Power Cutback.
   The default minimum power cutback. The power cutback is given in 1dB steps.
   To set a cutback of 10dB, the value 10 needs to be set. The value should be
   configured in integer dB values in ADSL2/2+. In case of ADSL1, it is
   recommended to configure values in the range of 0...12 dB in steps of 2 dB
   (0, 2, 4, 6, 8, 10, 12 dB) since only these values can be communicated to
   ATU-R in Channel Analysis via C-MSG1 according to 10.6.4.7/G.992.1.
   - Min. Value: 0D
   - Max. Value: 40D
   - Default Value: 0D

   - Special Value: FFFFH

   The value FFFFH enables mode specific settings by the following parameters 3
   to 9. It is not applicable for SELT and DMTscope; mode specific settings are not
   supported there.
   Moreover, in DMTscope the power cutback can be changed via the first parameter
   only when ADSL2+ is selected as bandwith in @ref _MSG_CMD_TEST_TX_CONTROL_SET_.
   In all other cases it will be 0.
   */
   T_HMH_ParaU16 Pcbdef;
   /** ADSL1 Minimum Power Cutback.

   The minimum power cutback in ADSL1 mode in dB. Only values of
   (0,2,4,6,8,10,12) are allowed. This parameter is only valid when pcbdef is
   FFFFH!
   - Min. Value: 0D
   - Max. Value: 12D
   - Default Value: 0D
   */
   T_HMH_ParaU16 Pcbadsl1;
   /** ADSL2 Minimum Power Cutback for Annexes A/B.

   Format as pcbdef. This parameter is only valid when pcbdef is FFFFH!
   - Min. Value: 0D
   - Max. Value: 40D
   - Default Value: 0D
   */
   T_HMH_ParaU16 Pcbadsl2AB;
   /** ADSL2+ Minimum Power Cutback for Annexes I/J.

   Format as pcbdef. This parameter is only valid when pcbdef is FFFFH!
   - Min. Value: 0D
   - Max. Value: 40D
   - Default Value: 0D
   */
   T_HMH_ParaU16 Pcbadsl2IJ;
   /** ADSL2 Minimum Power Cutback for Annex L Upstream Mask 1.

   Format as pcbdef. This parameter is only valid when pcbdef is FFFFH!
   - Min. Value: 0D
   - Max. Value: 40D
   - Default Value: 0D
   */
   T_HMH_ParaU16 Pcbadsl2L1;
   /** ADSL2 Minimum Power Cutback for Annex L Upstream Mask 2.

   Format as pcbdef. This parameter is only valid when pcbdef is FFFFH!
   - Min. Value: 0D
   - Max. Value: 40D
   - Default Value: 0D
   */
   T_HMH_ParaU16 Pcbadsl2L2;
   /** ADSL2 Minimum Power Cutback for Annex M.

   Format as pcbdef. This parameter is only valid when pcbdef is FFFFH!
   - Min. Value: 0D
   - Max. Value: 40D
   - Default Value: 0D
   */
   T_HMH_ParaU16 Pcbadsl2M;
   /** ADSL2+ Minimum Power Cutback for Annexes A/B.

   Format as pcbdef. This parameter is only valid when pcbdef is FFFFH!
   - Min. Value: 0D
   - Max. Value: 40D
   - Default Value: 0D
   */
   T_HMH_ParaU16 Pcbadsl2pAB;
   /** ADSL2+ Minimum Power Cutback for Annexes I/J.

   Format as pcbdef. This parameter is only valid when pcbdef is FFFFH!
   - Min. Value: 0D
   - Max. Value: 40D
   - Default Value: 0D
   */
   T_HMH_ParaU16 Pcbadsl2pIJ;
    /** ADSL2+ Minimum Power Cutback for Annex M.

   Format as pcbdef. This parameter is only valid when pcbdef is FFFFH!
   - Min. Value: 0D
   - Max. Value: 40D
   - Default Value: 0D
   */
   T_HMH_ParaU16 Pcbadsl2pM;
} T_HMH_CmdAdslPcbTxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ADSL_PCB_TX_SET_ ACK_ADSL_PCB_Tx_Set
 *  @{
 */

/** Message ID for ACK_ADSL_PCB_Tx_Set.  */
#define HMH_ACK_ADSL_PCB_TX_SET 0x8D00u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_CMD_PCB_CORRECTION_SET_ CMD_PCB_Correction_Set
 *  @{
 */

/** Message ID for CMD_PCB_Correction_Set. */
#define HMH_CMD_PCB_CORRECTION_SET 0x8D16u

/** Message properties for CMD_PCB_Correction_Set. */
#define HMH_CMD_PCB_CORRECTION_SET_EXTEND (HMH_CMD_PCB_CORRECTION_SET | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Sets the correction value for power cut-back on short loops.  */
typedef struct
{
   /** Gain .
   PCB Correction value in dB (Q8.8 format).
   Applicable for Annexes A and B.

   - Default Value:  0100H (ADSL Annex A)
   - Default Value:  0180H (ADSL Annex B)

   */
   T_HMH_ParaU16 Gain;
} T_HMH_CmdPcbCorrectionSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_ACK_PCB_CORRECTION_SET_ ACK_PCB_Correction_Set
 *  @{
 */

/** Message ID for ACK_PCB_Correction_Set. */
#define HMH_ACK_PCB_CORRECTION_SET 0x8D16u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_CMD_SPLIT_POINT_CONFIGURE_ CMD_Split_Point_Configure
 *  @{
 */

/** Message ID for CMD_Split_Point_Configure. */
#define HMH_CMD_SPLIT_POINT_CONFIGURE 0x8D14u

/** Message properties for CMD_Split_Point_Configure. */
#define HMH_CMD_SPLIT_POINT_CONFIGURE_EXTEND (HMH_CMD_SPLIT_POINT_CONFIGURE | PROP_ADSL_B | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Sets the split point for upstream and downstream tones. (For ADSL1 Annexes B only)
@note
The split point must be set consistently with the carrier masking configured
by @ref _MSG_CMD_ADSL_CAR_MASK_TX_SET_ and @ref _MSG_CMD_ADSL_CAR_MASK_RX_SET_ .

*/

typedef struct
{
   /** Tone.
   The first downstream transmit tone. By  applying the message the split point
   between upstream and downstream can be shifted for data rate optimization.
   The valid values are 0x3C, 0x3D, 0x3E, 0x3F, 0x40 (tones 60...64).
   Default is first downstream tone = tone 60.
   - Default Value: 0x3C
   */
   T_HMH_ParaU16 Tone;
} T_HMH_CmdSplitPointConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_ACK_SPLIT_POINT_CONFIGURE_ ACK_Split_Point_Configure
 *  @{
 */

/** Message ID for ACK_Split_Point_Configure. */
#define HMH_ACK_SPLIT_POINT_CONFIGURE 0x8D14u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_BEARER_CH_TX_O_SET_ CMD_Bearer_Ch_Tx_O_Set
 *  @{
 */

/** Message ID for CMD_Bearer_Ch_Tx_O_Set.  */
#define HMH_CMD_BEARER_CH_TX_O_SET 0x8800u

/** Message properties for CMD_Bearer_Ch_Tx_O_Set.  */
#define HMH_CMD_BEARER_CH_TX_O_SET_EXTEND (HMH_CMD_BEARER_CH_TX_O_SET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures the bearer channel in transmit direction for IFEC mode at
    the CO (=downstream direction). \n
    (Chapters 7.3.2.1-6 of G.997.1)

    @note
    For G.INP retransmission mode use @ref _MSG_CMD_RTX_BEARER_CH_TX_O_SET_.
*/
typedef struct
{
   /** Bearer Channel Selector.
    Selector field specifying for which DSL flavour and operation mode the subsequent
    parameter set of the message is valid.

    @note
    -# For "No BC, VDSL2 ... ROC" selections only a subset of the following
    parameters (like minINP) ) is relevant. The rest is ignored.
   */
   T_HMH_CmdBearerChTxOSetSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** Configuration values. */
    T_HMH_CmdBearerChTxOSetSingle tCmdBearerChTxOSetSingle;
} T_HMH_CmdBearerChTxOSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_BEARER_CH_TX_O_SET_ ACK_Bearer_Ch_Tx_O_Set
 *  @{
 */

/** Message ID for ACK_Bearer_Ch_Tx_O_Set.  */
#define HMH_ACK_BEARER_CH_TX_O_SET 0x8800u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_BEARER_CH_RX_O_SET_ CMD_Bearer_Ch_Rx_O_Set
 *  @{
 */

/** Message ID for CMD_Bearer_Ch_Rx_O_Set.  */
#define HMH_CMD_BEARER_CH_RX_O_SET 0x8802u

/** Message properties for CMD_Bearer_Ch_Rx_O_Set.  */
#define HMH_CMD_BEARER_CH_RX_O_SET_EXTEND (HMH_CMD_BEARER_CH_RX_O_SET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures the bearer channel in receive direction for IFEC mode at
    the CO (=upstream direction).  \n
    (Chapters 7.3.2.1-6 of G.997.1

    @note
    For G.INP retransmission mode use @ref _MSG_CMD_RTX_BEARER_CH_RX_O_SET_.
*/
typedef struct
{
    /** Bearer Channel Selector
    Selector field specifying for which bearer channel (BCx), DSL flavour and
    operation mode the subsequent parameter set of the message is valid.
    @note
    -# For "No BC, VDSL2 ... ROC" selections only a subset of the following
    parameters (like minINP) ) is relevant. The rest is ignored.
    */
    T_HMH_CmdBearerChRxOSetSel Selector;
    /** Reserved (padding)*/
    T_HMH_ParaU16 Res;
    /** Configuration values.  */
    T_HMH_CmdBearerChRxOSetSingle tCmdBearerChRxOSetSingle;
} T_HMH_CmdBearerChRxOSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_BEARER_CH_RX_O_SET_ ACK_Bearer_Ch_Rx_O_Set
 *  @{
 */

/** Message ID for ACK_Bearer_Ch_Rx_O_Set.  */
#define HMH_ACK_BEARER_CH_RX_O_SET 0x8802u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_BEARER_CH_TX_R_SET_ CMD_Bearer_Ch_Tx_R_Set
 *  @{
 */

/** Message ID for CMD_Bearer_Ch_Tx_R_Set.  */
#define HMH_CMD_BEARER_CH_TX_R_SET 0x8F0Bu

/** Message properties for CMD_Bearer_Ch_Tx_R_Set.  */
#define HMH_CMD_BEARER_CH_TX_R_SET_EXTEND (HMH_CMD_BEARER_CH_TX_R_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Configures the bearer channel 0 of the transmit direction at the CPE.
    Bearer channel configuration at the CPE is optional and just used to further
    limit the parameters usually configured at the CO.
*/
typedef struct
{
   /** Selector.
   Selector field specifying DSL flavour and TPS-TC type subsequent parameter set
   of the message is valid.
   */
   T_HMH_CmdBearerChTxRSetSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** Configuration values. */
    T_HMH_CmdBearerChTxRSetSingle tCmdBearerChTxRSetSingle;
} T_HMH_CmdBearerChTxRSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_BEARER_CH_TX_R_SET_ ACK_Bearer_Ch_Tx_R_Set
 *  @{
 */

/** Message ID for ACK_Bearer_Ch_Tx_R_Set.  */
#define HMH_ACK_BEARER_CH_TX_R_SET 0x8F0Bu

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_BEARER_CH_RX_R_SET_ CMD_Bearer_Ch_Rx_R_Set
 *  @{
 */

/** Message ID for CMD_Bearer_Ch_Rx_R_Set.  */
#define HMH_CMD_BEARER_CH_RX_R_SET 0x8F0Cu

/** Message properties for CMD_Bearer_Ch_Rx_R_Set.  */
#define HMH_CMD_BEARER_CH_RX_R_SET_EXTEND (HMH_CMD_BEARER_CH_RX_R_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Configures the bearer channel 0 of the receive direction at the CPE.
    Bearer channel configuration at the CPE is optional and just used to further
    limit the parameters usually configured at the CO.
*/
typedef struct
{
   /** Selector.
   Selector field specifying DSL flavour and TPS-TC type subsequent parameter set
   of the message is valid.
   */
   T_HMH_CmdBearerChRxRSetSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** Configuration values. */
    T_HMH_CmdBearerChRxRSetSingle tCmdBearerChRxRSetSingle;
} T_HMH_CmdBearerChRxRSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_BEARER_CH_RX_R_SET_ ACK_Bearer_Ch_Rx_R_Set
 *  @{
 */

/** Message ID for ACK_Bearer_Ch_Rx_R_Set.  */
#define HMH_ACK_BEARER_CH_RX_R_SET 0x8F0Cu

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_LATENCY_PATH_TX_SET_ CMD_Latency_Path_Tx_Set
 *  @{
 */

/** Message ID for CMD_Latency_Path_Tx_Set.  */
#define HMH_CMD_LATENCY_PATH_TX_SET 0x8805u

/** Message properties for CMD_Latency_Path_Tx_Set.  */
#define HMH_CMD_LATENCY_PATH_TX_SET_EXTEND (HMH_CMD_LATENCY_PATH_TX_SET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** The message selects the latency paths to be used and maps bearer channels to them,
    for transmit direction.
    - In ADSL1, this is the mapping to be used actually.
    - In ADSL2/2+, VDSL2 without retransmission and without ROC, the CO-FW just
      uses the number of used bearer channels and latency paths for the transmit direction.
      The mapping of BCs to LPs is done by the CPE.
    - If retransmission or ROC (VDSL only) is used, the number of active bearers
      and the mapping are implicitely determined (BC0 only, mapped to LP1).

    @note
    In case of ADSL1 single latency, LP1 has to be used for a fast path and
    LP0 for an interleaved path.
 */
typedef struct
{
   /** Selector. */
   T_HMH_CmdLatencyPathTxSetSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** Configuration values - see @ref T_HMH_CmdLatencyPathTxSetSetSingle for details. */
   T_HMH_CmdLatencyPathTxSetSetSingle tSetSingle;
} T_HMH_CmdLatencyPathTxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_LATENCY_PATH_TX_SET_ ACK_Latency_Path_Tx_Set
 *  @{
 */

/** Message ID for ACK_Latency_Path_Tx_Set.  */
#define HMH_ACK_LATENCY_PATH_TX_SET 0x8805u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_LATENCY_PATH_RX_SET_ CMD_Latency_Path_Rx_Set
 *  @{
 */

/** Message ID for CMD_Latency_Path_Rx_Set.  */
#define HMH_CMD_LATENCY_PATH_RX_SET 0x8806u

/** Message properties for CMD_Latency_Path_Rx_Set.  */
#define HMH_CMD_LATENCY_PATH_RX_SET_EXTEND (HMH_CMD_LATENCY_PATH_RX_SET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** The message selects the latency paths to be used and assigns bearer channels to them,
    for receive direction.

    @note
    In case of ADSL1 single latency, LP1 has to be used for a fast path and LP0 for an interleaved path. */
typedef struct
{
   /** Selector. */
   T_HMH_CmdLatencyPathRxSetSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** Configuration values */
   T_HMH_CmdLatencyPathRxSetSetSingle tSetSingle;
} T_HMH_CmdLatencyPathRxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_LATENCY_PATH_RX_SET_ ACK_Latency_Path_Rx_Set
 *  @{
 */

/** Message ID for ACK_Latency_Path_Rx_Set.  */
#define HMH_ACK_LATENCY_PATH_RX_SET 0x8806u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ALGORITHM_CONTROL_SET_ CMD_Algorithm_Control_Set
 *  @{
 */

/** Message ID for CMD_Algorithm_Control_Set.  */
#define HMH_CMD_ALGORITHM_CONTROL_SET 0x8502u

/** Message properties for CMD_Algorithm_Control_Set.  */
#define HMH_CMD_ALGORITHM_CONTROL_SET_EXTEND (HMH_CMD_ALGORITHM_CONTROL_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/*===================   UP  start ===========================================================*/

/* Mark: #if 0  */
/** IAC: Reserved. */
#define HMH_8502_IAC15_ENA_MASK 0x8000u
/** IAC: Bit offset of HMH_8502_IAC15_ENA_MASK.  */
#define HMH_8502_IAC15_ENA_POS 15
/** IAC: Reserved. */
#define HMH_8502_IAC14_ENA_MASK 0x4000u
/** IAC: Bit offset of HMH_8502_IAC14_ENA_MASK.  */
#define HMH_8502_IAC14_ENA_POS 14
/** IAC: Reserved. */
#define HMH_8502_IAC13_ENA_MASK 0x2000u
/** IAC: Bit offset of HMH_8502_IAC13_ENA_MASK.  */
#define HMH_8502_IAC13_ENA_POS 13
/** IAC: Reserved. */
#define HMH_8502_IAC12_ENA_MASK 0x1000u
/** IAC: Bit offset of HMH_8502_IAC12_ENA_MASK.  */
#define HMH_8502_IAC12_ENA_POS 12
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/** IAC: Reserved. */
#define HMH_8502_IAC11_ENA_MASK 0x0800u
/** IAC: Bit offset of HMH_8502_IAC11_ENA_MASK.  */
#define HMH_8502_IAC11_ENA_POS 11

/** IAC: Enable-Bit for Advanced T1.413 Tone Detection (ADSL only).
This bit enables an additional power criteria for T1.413 tone detection and helps to avoid
that disturbers are detected as T1.413 tone. It should be enabled in cases of misdetections.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_IAC10_ENA_MASK 0x0400u
/** IAC: Bit offset of HMH_8502_IAC10_ENA_MASK.  */
#define HMH_8502_IAC10_ENA_POS 10
/** IAC: Enable-Bit for Digital Echo Canceller(DEC).
VDSL only (In ADSL it is always on.)
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_IAC9_ENA_MASK 0x0200u
/** Bit offset of HMH_8502_IAC9_ENA_MASK. */
#define HMH_8502_IAC9_ENA_POS 9

/** IAC: Conservative UPBO application (VDSL-CO only).
"Conservative" means avoiding risks of US PSD violations.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
 */
#define HMH_8502_IAC8_ENA_MASK 0x0100u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Bit offset of HMH_8502_IAC8_ENA_MASK. */
#define HMH_8502_IAC8_ENA_POS 8

/** IAC: Enable-Bit for DEC Training Boost Suppression (ADSL only).
To be enabled for debug/test purposes only. (If enabled, the signal power during DEC training is reduced.)
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_IAC7_ENA_MASK 0x0080u
/** Bit offset of HMH_8502_IAC7_ENA_MASK. */
#define HMH_8502_IAC7_ENA_POS 7
/** IAC: Enable-Bit Windowing (ADSL2+ only).
(In VDSL it cannot be switched off.)
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0 (ADSL2+)
*/
#define HMH_8502_IAC6_ENA_MASK 0x0040u
/** Bit offset of HMH_8502_IAC6_ENA_MASK. */
#define HMH_8502_IAC6_ENA_POS 6
/** IAC: Reserved. */
#define HMH_8502_IAC5_ENA_MASK 0x0020u
/** Bit offset of HMH_8502_IAC5_ENA_MASK. */
#define HMH_8502_IAC5_ENA_POS 5
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** IAC: Enable-Bit for MEDLEY Multi-Synch (VDSL only).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_IAC4_ENA_MASK 0x0010u
/** Bit offset of HMH_8502_IAC4_ENA_MASK. */
#define HMH_8502_IAC4_ENA_POS 4
#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** IAC: Enable-Bit for Multitap frequency-domain equalization (MFDQ).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_IAC3_ENA_MASK 0x0008u
/** Bit offset of HMH_8502_IAC3_ENA_MASK. */
#define HMH_8502_IAC3_ENA_POS 3
#endif /* Not for RIGEL ... */
/** IAC: Reserved. */
#define HMH_8502_IAC3_ENA_MASK 0x0008u
/** Bit offset of HMH_8502_IAC3_ENA_MASK. */
#define HMH_8502_IAC3_ENA_POS 3

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Bit offset of HMH_8502_IAC2_ENA_MASK. */
#define HMH_8502_IAC2_ENA_POS 2
#endif /* Not for RIGEL ... */

/** IAC: Reserved. */
#define HMH_8502_IAC2_ENA_MASK 0x0004u
/** Bit offset of HMH_8502_IAC2_ENA_MASK. */
#define HMH_8502_IAC2_ENA_POS 2

/** IAC: Enable-Bit for Hybrid Training.
This function is applicable if an adaptive hybrid is used.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1

   @note
   There are several kinds of hybrids (depending on the band plan) which are of
   two different types: adaptive hybrids that are used at the CO side only and
   (non-adaptive) hybrids with filters, which are used in the CPE.
*/
#define HMH_8502_IAC1_ENA_MASK 0x0002u
/** Bit offset of HMH_8502_IAC1_ENA_MASK. */
#define HMH_8502_IAC1_ENA_POS 1

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** IAC: Reserved. */
#define HMH_8502_IAC0_ENA_MASK 0x0001u
/** Bit offset of HMH_8502_IAC0_ENA_MASK. */
#define HMH_8502_IAC0_ENA_POS 0
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** IAC: Reserved. */
#define HMH_8502_IAC0_ENA_MASK 0x0001u
/** Bit offset of HMH_8502_IAC0_ENA_MASK. */
#define HMH_8502_IAC0_ENA_POS 0


/*===================   UP  DIS start ===========================================================*/

/* Mark: #if 0  */
/** IAC: Reserved. */
#define HMH_8502_IAC15_DIS_MASK 0x8000u
/** IAC: Bit offset of HMH_8502_IAC15_DIS_MASK.  */
#define HMH_8502_IAC15_DIS_POS 15
/** IAC: Reserved. */
#define HMH_8502_IAC14_DIS_MASK 0x4000u
/** IAC: Bit offset of HMH_8502_IAC14_DIS_MASK.  */
#define HMH_8502_IAC14_DIS_POS 14
/** IAC: Reserved. */
#define HMH_8502_IAC13_DIS_MASK 0x2000u
/** IAC: Bit offset of HMH_8502_IAC13_DIS_MASK.  */
#define HMH_8502_IAC13_DIS_POS 13
/** IAC: Reserved. */
#define HMH_8502_IAC12_DIS_MASK 0x1000u
/** IAC: Bit offset of HMH_8502_IAC12_DIS_MASK.  */
#define HMH_8502_IAC12_DIS_POS 12
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/** IAC: Reserved. */
#define HMH_8502_IAC11_DIS_MASK 0x0800u
/** IAC: Bit offset of HMH_8502_IAC11_DIS_MASK.  */
#define HMH_8502_IAC11_DIS_POS 11

/** IAC: Disable-Bit for Advanced T1.413 Tone Detection (ADSL only).
See description of @ref HMH_8502_IAC10_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL)
*/
#define HMH_8502_IAC10_DIS_MASK 0x0400u
/** IAC: Bit offset of HMH_8502_IAC10_DIS_MASK.  */
#define HMH_8502_IAC10_DIS_POS 10
/** IAC: Disable-Bit for Digital Echo Canceller(DEC).
See description of @ref HMH_8502_IAC9_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_IAC9_DIS_MASK 0x0200u
/** Bit offset of HMH_8502_IAC9_DIS_MASK. */
#define HMH_8502_IAC9_DIS_POS 9

/** IAC: Disable-Bit for Conservative UPBO application (VDSL-CO only).
See description of @ref HMH_8502_IAC8_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
 */
#define HMH_8502_IAC8_DIS_MASK 0x0100u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Bit offset of HMH_8502_IAC8_DIS_MASK. */
#define HMH_8502_IAC8_DIS_POS 8

/** IAC: Disable-Bit for DEC Training Boost Suppression (ADSL only).
See description of @ref HMH_8502_IAC7_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL)
*/
#define HMH_8502_IAC7_DIS_MASK 0x0080u
/** Bit offset of HMH_8502_IAC7_DIS_MASK. */
#define HMH_8502_IAC7_DIS_POS 7
/** IAC: Disable-Bit Windowing (ADSL2+ only).
See description of @ref HMH_8502_IAC6_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL2+)
*/
#define HMH_8502_IAC6_DIS_MASK 0x0040u
/** Bit offset of HMH_8502_IAC6_DIS_MASK. */
#define HMH_8502_IAC6_DIS_POS 6
/** IAC: Reserved. */
#define HMH_8502_IAC5_DIS_MASK 0x0020u
/** Bit offset of HMH_8502_IAC5_DIS_MASK. */
#define HMH_8502_IAC5_DIS_POS 5
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** IAC: Disable-Bit for MEDLEY Multi-Synch (VDSL only).
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_IAC4_DIS_MASK 0x0010u
/** Bit offset of HMH_8502_IAC4_DIS_MASK. */
#define HMH_8502_IAC4_DIS_POS 4
#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** IAC: Disable-Bit for Multitap frequency-domain equalization (MFDQ).
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/

/** IAC: Reserved. */
#define HMH_8502_IAC3_DIS_MASK 0x0008u
/** Bit offset of HMH_8502_IAC3_DIS_MASK. */
#define HMH_8502_IAC3_DIS_POS 3
#endif /* Not for RIGEL ... */

#define HMH_8502_IAC3_DIS_MASK 0x0008u
/** Bit offset of HMH_8502_IAC3_DIS_MASK. */
#define HMH_8502_IAC3_DIS_POS 3

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** IAC: Reserved. */
#define HMH_8502_IAC2_DIS_MASK 0x0004u
/** Bit offset of HMH_8502_IAC2_DIS_MASK. */
#define HMH_8502_IAC2_DIS_POS 2
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** IAC: Reserved. */
#define HMH_8502_IAC2_DIS_MASK 0x0004u
/** Bit offset of HMH_8502_IAC2_DIS_MASK. */
#define HMH_8502_IAC2_DIS_POS 2

/** IAC: Disable-Bit for Hybrid Training.
See description of @ref HMH_8502_IAC1_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0 (VINAX-Hybrids)
\li Default Value: 1 (GEMINAX-Hybrids)
*/
#define HMH_8502_IAC1_DIS_MASK 0x0002u
/** Bit offset of HMH_8502_IAC1_DIS_MASK. */
#define HMH_8502_IAC1_DIS_POS 1

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** IAC: Reserved. */
#define HMH_8502_IAC0_DIS_MASK 0x0001u
/** Bit offset of HMH_8502_IAC0_DIS_MASK. */
#define HMH_8502_IAC0_DIS_POS 0
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** IAC: Reserved. */
#define HMH_8502_IAC0_DIS_MASK 0x0001u
/** Bit offset of HMH_8502_IAC0_DIS_MASK. */
#define HMH_8502_IAC0_DIS_POS 0

/*===================   UP2  start ===========================================================*/
/** Framing: Reserved. */
#define HMH_8502_Framing15_ENA_MASK 0x8000u
/** Framing: Bit offset of HMH_8502_Framing15_ENA_MASK.  */
#define HMH_8502_Framing15_ENA_POS 15
/** Framing: Reserved. */
#define HMH_8502_Framing14_ENA_MASK 0x4000u
/** Framing: Bit offset of HMH_8502_Framing14_ENA_MASK.  */
#define HMH_8502_Framing14_ENA_POS 14
/** Framing: Reserved. */
#define HMH_8502_Framing13_ENA_MASK 0x2000u
/** Framing: Bit offset of HMH_8502_Framing13_ENA_MASK.  */
#define HMH_8502_Framing13_ENA_POS 13
/** Framing: Reserved. */
#define HMH_8502_Framing12_ENA_MASK 0x1000u
/** Framing: Bit offset of HMH_8502_Framing12_ENA_MASK.  */
#define HMH_8502_Framing12_ENA_POS 12
/** Framing: Reserved. */
#define HMH_8502_Framing11_ENA_MASK 0x0800u
/** Framing: Bit offset of HMH_8502_Framing11_ENA_MASK.  */
#define HMH_8502_Framing11_ENA_POS 11
/** Framing: Reserved. */
#define HMH_8502_Framing10_ENA_MASK 0x0400u
/** Framing: Bit offset of HMH_8502_Framing10_ENA_MASK.  */
#define HMH_8502_Framing10_ENA_POS 10
/** Framing: Reserved.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Framing9_ENA_MASK 0x0200u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Bit offset of HMH_8502_Framing9_ENA_MASK. */
#define HMH_8502_Framing9_ENA_POS 9

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Framing: Enable-Bit for 17-bit constellations downstream (ADSL only).
This bit enables the support of bit loading up to 17 bits downstream in ADSL2/2+ if supported by the LQ CPE (LQ end-to-end feature).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0 (ADSL)
*/
#define HMH_8502_Framing8_ENA_MASK 0x0100u
/** Bit offset of HMH_8502_Framing8_ENA_MASK. */
#define HMH_8502_Framing8_ENA_POS 8
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing8_ENA_MASK 0x0100u
/** Bit offset of HMH_8502_Framing8_ENA_MASK. */
#define HMH_8502_Framing8_ENA_POS 8

/** Framing: Enable-Bit for Upstream Extended Optional S=1/64 (VDSL only).
(See Table 9-7 of G.993.2)
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Framing7_ENA_MASK 0x0080u
/** Bit offset of HMH_8502_Framing7_ENA_MASK. */
#define HMH_8502_Framing7_ENA_POS 7
/** Framing: Enable-Bit for Downstream Extended Optional S=1/64 (VDSL only).
(See Table 9-7 of G.993.2)
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Framing6_ENA_MASK 0x0040u
/** Bit offset of HMH_8502_Framing6_ENA_MASK. */
#define HMH_8502_Framing6_ENA_POS 6

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Framing: Enable-Bit for Addition of Fractional INPus.
This bit enables the addition of fractional INP upstream. If enabled the fractional INP
value of CMD_Frac_INP_US_Set[FRAC_INP] will be added to the configured value of
CMD_Bearer_Ch_US_Set[Min_INP] for bearer channel 0 upstream so that the sum of INP values
will be taken into account for the framing parameter generation. This addition is effective
only in ADSL2x modes.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0 (ADSL2/2+)
*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#define HMH_8502_Framing5_ENA_MASK 0x0020u
/** Bit offset of HMH_8502_Framing5_ENA_MASK. */
#define HMH_8502_Framing5_ENA_POS 5
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing5_ENA_MASK 0x0020u
/** Bit offset of HMH_8502_Framing5_ENA_MASK. */
#define HMH_8502_Framing5_ENA_POS 5

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
      /* Remove switch. Always enabled. */
/** Framing: Enable-Bit for Extended Downstream Framing (ADSL2/2+ only).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1 (ADSL2/2+)
*/
#define HMH_8502_Framing4_ENA_MASK 0x0010u
/** Bit offset of HMH_8502_Framing4_ENA_MASK. */
#define HMH_8502_Framing4_ENA_POS 4
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing4_ENA_MASK 0x0010u
/** Bit offset of HMH_8502_Framing4_ENA_MASK. */
#define HMH_8502_Framing4_ENA_POS 4

/** Framing: Enable-Bit for Extended Upstream Interleaving (ADSL2/2+ only).
(G.hs Amendment 3) \n
This is the standard compliant extension of interleaver capabilities in upstream latency path #0.
Enhanced upstream framing capabilities:
\li Dp up to 64
\li power of 2 values
\li US interleaver memory: 1.8kB
If enabled the mode with the best capabilities supported by both sides(ATU-R and ATU-C) will be
selected automatically.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Framing3_ENA_MASK 0x0008u
/** Bit offset of HMH_8502_Framing3_ENA_MASK. */
#define HMH_8502_Framing3_ENA_POS 3

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
      /* Feature shall be always on without any switch. */
/** Framing: Enable-Bit for Support of S=1/2 (ADSL1 only).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0 (ADSL1)
*/
#define HMH_8502_Framing2_ENA_MASK 0x0004u
/** Bit offset of HMH_8502_Framing2_ENA_MASK. */
#define HMH_8502_Framing2_ENA_POS 2
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing2_ENA_MASK 0x0004u
/** Bit offset of HMH_8502_Framing2_ENA_MASK. */
#define HMH_8502_Framing2_ENA_POS 2

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Framing: Enable-Bit for Enhanced Downstream Interleaving (ADSL2/2+; LQ end-to-end feature).
Proprietary extension of interleaver capabilities in downstream latency path 0.
Enhanced downstream framing capabilities in case of VINAX V3.x:
- Parameter Dp up to 1023 (1,2,3,4,5. .., 1022, 1023)
- ( - 1) * (Np - 1) = 32*1024
- Min Sp = 1/32

The standard compliant ADSL2+ LP0 downstream interleaving as defined in amendment 3
of G.992.5 is supported and always enabled:
- with MinSp = 1/16
- (Np-1)*(Dp-1) <= 24000
- Dp = 1, 2, 4, 8, 16, 32, 64, 96, 128, 160, 192, 224, 256, 288, 320, 352, 384, 416, 448, 480, 511

If enabled the mode with the best capabilities supported by both sides(ATU-R and
ATU-C) will be selected automatically.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0

*/
#define HMH_8502_Framing1_ENA_MASK 0x0002u
/** Bit offset of HMH_8502_Framing1_ENA_MASK. */
#define HMH_8502_Framing1_ENA_POS 1
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing1_ENA_MASK 0x0002u
/** Bit offset of HMH_8502_Framing1_ENA_MASK. */
#define HMH_8502_Framing1_ENA_POS 1

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
      /* Remove Feature. Standardized solution to be used. */
/** Framing: Enable-Bit for Enhanced Upstream Interleaving (ADSL2/2+; LQ end-to-end feature).
- 1: Enabled
- 0: No Effect
- Default Value: 0

There is a also a similar standard feature (see bit IAC5 in Parameter 3).
This bit enables enhanced upstream framing parameter support in ADSL2/2+, i.e. proprietary
extension of interleaver capabilities in upstream latency path 0 if supported by the LQ CPE (LQ end-to-end feature).
Enhanced upstream framing capabilities:
- Dp up to 64
- ( - 1) * (Np - 1) = 4000
- Min Sp = 1/32

If enabled the mode with the best capabilities supported by both sides (ATU-R and
ATU-C) will be selected automatically.
*/
#define HMH_8502_Framing0_ENA_MASK 0x0001u
/** Bit offset of HMH_8502_Framing0_ENA_MASK. */
#define HMH_8502_Framing0_ENA_POS 0
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing0_ENA_MASK 0x0001u
/** Bit offset of HMH_8502_Framing0_ENA_MASK. */
#define HMH_8502_Framing0_ENA_POS 0

/*===================   UP2  DIS start ===========================================================*/
/** Framing: Reserved. */
#define HMH_8502_Framing15_DIS_MASK 0x8000u
/** Framing: Bit offset of HMH_8502_Framing15_DIS_MASK.  */
#define HMH_8502_Framing15_DIS_POS 15
/** Framing: Reserved. */
#define HMH_8502_Framing14_DIS_MASK 0x4000u
/** Framing: Bit offset of HMH_8502_Framing14_DIS_MASK.  */
#define HMH_8502_Framing14_DIS_POS 14
/** Framing: Reserved. */
#define HMH_8502_Framing13_DIS_MASK 0x2000u
/** Framing: Bit offset of HMH_8502_Framing13_DIS_MASK.  */
#define HMH_8502_Framing13_DIS_POS 13
/** Framing: Reserved. */
#define HMH_8502_Framing12_DIS_MASK 0x1000u
/** Framing: Bit offset of HMH_8502_Framing12_DIS_MASK.  */
#define HMH_8502_Framing12_DIS_POS 12
/** Framing: Reserved. */
#define HMH_8502_Framing11_DIS_MASK 0x0800u
/** Framing: Bit offset of HMH_8502_Framing11_DIS_MASK.  */
#define HMH_8502_Framing11_DIS_POS 11
/** Framing: Reserved. */
#define HMH_8502_Framing10_DIS_MASK 0x0400u
/** Framing: Bit offset of HMH_8502_Framing10_DIS_MASK.  */
#define HMH_8502_Framing10_DIS_POS 10
/** Framing: Reserved.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Framing9_DIS_MASK 0x0200u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Bit offset of HMH_8502_Framing9_DIS_MASK. */
#define HMH_8502_Framing9_DIS_POS 9

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Framing: Disable-Bit for 17-bit constellations downstream (ADSL only).
See description of @ref HMH_8502_Framing8_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Framing8_DIS_MASK 0x0100u
/** Bit offset of HMH_8502_Framing8_DIS_MASK. */
#define HMH_8502_Framing8_DIS_POS 8
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing8_DIS_MASK 0x0100u
/** Bit offset of HMH_8502_Framing8_DIS_MASK. */
#define HMH_8502_Framing8_DIS_POS 8

/** Framing: Disable-Bit for Upstream Extended Optional S=1/64 (VDSL only).
(See Table 9-7 of G.993.2)
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Framing7_DIS_MASK 0x0080u
/** Bit offset of HMH_8502_Framing7_DIS_MASK. */
#define HMH_8502_Framing7_DIS_POS 7
/** Framing: Disable-Bit for Downstream Extended Optional S=1/64 (VDSL only).
(See Table 9-7 of G.993.2)
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Framing6_DIS_MASK 0x0040u
/** Bit offset of HMH_8502_Framing6_DIS_MASK. */
#define HMH_8502_Framing6_DIS_POS 6

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Framing: Disable-Bit for Addition of Fractional INPus.
See description of @ref HMH_8502_Framing5_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
 */
#define HMH_8502_Framing5_DIS_MASK 0x0020u
/** Bit offset of HMH_8502_Framing5_DIS_MASK. */
#define HMH_8502_Framing5_DIS_POS 5
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing5_DIS_MASK 0x0020u
/** Bit offset of HMH_8502_Framing5_DIS_MASK. */
#define HMH_8502_Framing5_DIS_POS 5

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
      /* Remove switch. Always enabled. */
/** Framing: Disable-Bit for Extended Downstream Framing (ADSL2/2+ only).
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0 (ADSL2/2+)
*/
#define HMH_8502_Framing4_DIS_MASK 0x0010u
/** Bit offset of HMH_8502_Framing4_DIS_MASK. */
#define HMH_8502_Framing4_DIS_POS 4
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing4_DIS_MASK 0x0010u
/** Bit offset of HMH_8502_Framing4_DIS_MASK. */
#define HMH_8502_Framing4_DIS_POS 4

/** Framing: Disable-Bit for Extended Upstream Framing (ADSL2/2+ only).
See description of @ref HMH_8502_Framing3_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0 (ADSL2/2+)
*/
#define HMH_8502_Framing3_DIS_MASK 0x0008u
/** Bit offset of HMH_8502_Framing3_DIS_MASK. */
#define HMH_8502_Framing3_DIS_POS 3

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Framing: Disable-Bit for Support of S=1/2 (ADSL1 only).
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL1)
*/
#define HMH_8502_Framing2_DIS_MASK 0x0004u
/** Bit offset of HMH_8502_Framing2_DIS_MASK. */
#define HMH_8502_Framing2_DIS_POS 2
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing2_DIS_MASK 0x0004u
/** Bit offset of HMH_8502_Framing2_DIS_MASK. */
#define HMH_8502_Framing2_DIS_POS 2

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Framing: Disable-Bit for Enhanced Downstream Interleaving (ADSL2/2+; LQ end-to-end feature).
See description of @ref HMH_8502_Framing1_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL2/2+)
*/
#define HMH_8502_Framing1_DIS_MASK 0x0002u
/** Bit offset of HMH_8502_Framing1_DIS_MASK. */
#define HMH_8502_Framing1_DIS_POS 1
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing1_DIS_MASK 0x0002u
/** Bit offset of HMH_8502_Framing1_DIS_MASK. */
#define HMH_8502_Framing1_DIS_POS 1

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
      /* Remove Feature. Standardized solution to be used. */
/** Framing: Disable-Bit for Enhanced Upstream Interleaving (ADSL2/2+; LQ end-to-end feature).
See description of @ref HMH_8502_Framing0_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL2/2+)
*/
#define HMH_8502_Framing0_DIS_MASK 0x0001u
/** Bit offset of HMH_8502_Framing0_DIS_MASK. */
#define HMH_8502_Framing0_DIS_POS 0
#endif /* Not for RIGEL ... */

/** Framing: Reserved. */
#define HMH_8502_Framing0_DIS_MASK 0x0001u
/** Bit offset of HMH_8502_Framing0_DIS_MASK. */
#define HMH_8502_Framing0_DIS_POS 0

/*===================   UP3  start ===========================================================*/
#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD15_ENA_MASK 0x8000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD15_ENA_MASK.  */
#define HMH_8502_Power_PSD15_ENA_POS 15
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD15_ENA_MASK 0x8000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD15_ENA_MASK.  */
#define HMH_8502_Power_PSD15_ENA_POS 15


/** Power_PSD: Enable bit for Dynamic Power Adjustment (DPA) in VDSL.
   Enable bit for DPA, which does MAXSNRMus Showtime supervision with fine gains.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0

@note
-# Supported since FW w.5.x.y.z.a.
-# The same feature in ADSL is enabled by @ref _MSG_CMD_INTEROP_CONFIG_SET_,
bit @ref HMH_8852_IOPCONF_A3_ENA_MASK.
*/
#define HMH_8502_Power_PSD14_DPA_VDSL_ENA_MASK 0x4000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD14_DPA_VDSL_ENA_MASK.  */
#define HMH_8502_Power_PSD14_DPA_VDSL_ENA_POS 14

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD13_ENA_MASK 0x2000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD13_ENA_MASK.  */
#define HMH_8502_Power_PSD13_ENA_POS 13
/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD12_ENA_MASK 0x1000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD12_ENA_MASK.  */
#define HMH_8502_Power_PSD12_ENA_POS 12
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD12_ENA_MASK 0x1000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD12_ENA_MASK.  */
#define HMH_8502_Power_PSD12_ENA_POS 12

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Enable bit for DS target margin reduction by 0.2dB in fixed rate
configurations (ADSL2/2+ only).

\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Power_PSD11_ENA_MASK 0x0800u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Power_PSD: Bit offset of HMH_8502_Power_PSD11_ENA_MASK.  */
#define HMH_8502_Power_PSD11_ENA_POS 11
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD11_ENA_MASK 0x0800u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD11_ENA_MASK.  */
#define HMH_8502_Power_PSD11_ENA_POS 11


#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD10_ENA_MASK 0x0400u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD10_ENA_MASK.  */
#define HMH_8502_Power_PSD10_ENA_POS 10

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Enable-Bit for 2nd training on long loops (ADSL only).
Enables optional second training on long loops.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Power_PSD9_ENA_MASK 0x0200u
/** Bit offset of HMH_8502_Power_PSD9_ENA_MASK. */
#define HMH_8502_Power_PSD9_ENA_POS 9
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD9_ENA_MASK 0x0200u
/** Bit offset of HMH_8502_Power_PSD9_ENA_MASK. */
#define HMH_8502_Power_PSD9_ENA_POS 9

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
      /* FW shall always work as if enabled */
/** Parameter1: Enable bit for Improved PSD Ceiling Method (VDSL only).
   Enabling means usage of a new PSD ceiling mechanism, optimized for the new
   unceiled PSD approach.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#define HMH_8502_Power_PSD8_NEWCEIL_ENA_MASK 0x0100u
/** Bit offset of HMH_8502_Power_PSD8_NEWCEIL_ENA_MASK. */
#define HMH_8502_Power_PSD8_NEWCEIL_ENA_POS 8
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD8_ENA_MASK 0x0100u
/** Bit offset of HMH_8502_Power_PSD8_ENA_MASK. */
#define HMH_8502_Power_PSD8_ENA_POS 8

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Enable-Bit for Margin-Ceiling (ADSL only).
If margin ceiling is enabled, the noise margin is kept to the MAXSNRMds value
programmed with @ref _MSG_CMD_NOISE_MARGIN_SET_; a 2nd training may take place in
order to reduce the downstream power.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0 (ADSL)
*/
#define HMH_8502_Power_PSD7_ENA_MASK 0x0080u
/** Bit offset of HMH_8502_Power_PSD7_ENA_MASK. */
#define HMH_8502_Power_PSD7_ENA_POS 7
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD7_ENA_MASK 0x0080u
/** Bit offset of HMH_8502_Power_PSD7_ENA_MASK. */
#define HMH_8502_Power_PSD7_ENA_POS 7

/** Power_PSD: Enable-Bit for Tx PSD Scaling.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Power_PSD6_ENA_MASK 0x0040u
/** Bit offset of HMH_8502_Power_PSD6_ENA_MASK. */
#define HMH_8502_Power_PSD6_ENA_POS 6

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Enable-Bit for Carrier Masking US from Tssi Message in ADSL2x.
If set, the upstream carrier masking information for ADSL2x will be taken from the
message @ref _MSG_CMD_TSSI_RX_ADSL_SET_ instead of @ref _MSG_CMD_ADSL_CAR_MASK_RX_SET_ .
If disabled the upstream carrier masking information for ADSL2x will be taken
from both @ref _MSG_CMD_TSSI_RX_ADSL_SET_ and @ref _MSG_CMD_ADSL_CAR_MASK_RX_SET_.
The upstream carrier masking information for ADSL1 will be taken always from
message @ref _MSG_CMD_ADSL_CAR_MASK_RX_SET_.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0 (ADSL2/2+)
*/
#define HMH_8502_Power_PSD5_ENA_MASK 0x0020u
/** Bit offset of HMH_8502_Power_PSD5_ENA_MASK. */
#define HMH_8502_Power_PSD5_ENA_POS 5
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD5_ENA_MASK 0x0020u
/** Bit offset of HMH_8502_Power_PSD5_ENA_MASK. */
#define HMH_8502_Power_PSD5_ENA_POS 5

/** Power_PSD: Enable-Bit for (additional) usage of tones 1-32 in ADSL1/2/2+ Anx B.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Power_PSD4_ENA_MASK 0x0010u
/** Bit offset of HMH_8502_Power_PSD4_ENA_MASK. */
#define HMH_8502_Power_PSD4_ENA_POS 4

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Enable-Bit for US PSD Shape Support for Annex J/M (ADSL2/2+ only).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0

   @note
   It maps to NPAR(2) Bit "PSD shape support". Only if enabled, US PSD shape as
   configured with @ref _MSG_CMD_ADSL_PSD_SHAPE_RX_SET_ is sent to the CPE and
   can become effective.
*/
#define HMH_8502_Power_PSD3_ENA_MASK 0x0008u
/** Bit offset of HMH_8502_Power_PSD3_ENA_MASK. */
#define HMH_8502_Power_PSD3_ENA_POS 3
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD3_ENA_MASK 0x0008u
/** Bit offset of HMH_8502_Power_PSD3_ENA_MASK. */
#define HMH_8502_Power_PSD3_ENA_POS 3

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Enable-Bit for PCB Correction (ADSL only).
Used to decrease Tx-Power if PARR is off.
See also @ref _MSG_CMD_PCB_CORRECTION_SET_
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1 (ADSL)
*/
#define HMH_8502_Power_PSD2_ENA_MASK 0x0004u
/** Bit offset of HMH_8502_Power_PSD2_ENA_MASK. */
#define HMH_8502_Power_PSD2_ENA_POS 2
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD2_ENA_MASK 0x0004u
/** Bit offset of HMH_8502_Power_PSD2_ENA_MASK. */
#define HMH_8502_Power_PSD2_ENA_POS 2

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Enable-Bit for Downstream Power-Ceiling (ADSL1 only).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0 (ADSL1)
*/
#define HMH_8502_Power_PSD1_ENA_MASK 0x0002u
/** Bit offset of HMH_8502_Power_PSD1_ENA_MASK. */
#define HMH_8502_Power_PSD1_ENA_POS 1
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD1_ENA_MASK 0x0002u
/** Bit offset of HMH_8502_Power_PSD1_ENA_MASK. */
#define HMH_8502_Power_PSD1_ENA_POS 1

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Enable-Bit for High-Pass Filter (ADSL2+ CO only).
The bit enables high-pass filter settings loaded by message @ref _MSG_CMD_TX_HP_FILTER_CONFIGURE_
It is intended to be used for ADSL2+ PSD masks as shown in figure 8-2/G.992.5.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0 (ADSL2+)
*/
#define HMH_8502_Power_PSD0_ENA_MASK 0x0001u
/** Bit offset of HMH_8502_Power_PSD0_ENA_MASK. */
#define HMH_8502_Power_PSD0_ENA_POS 0
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD0_ENA_MASK 0x0001u
/** Bit offset of HMH_8502_Power_PSD0_ENA_MASK. */
#define HMH_8502_Power_PSD0_ENA_POS 0

/*===================   UP3  DIS start ===========================================================*/
#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD15_DIS_MASK 0x8000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD15_DIS_MASK.  */
#define HMH_8502_Power_PSD15_DIS_POS 15
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD15_DIS_MASK 0x8000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD15_DIS_MASK.  */
#define HMH_8502_Power_PSD15_DIS_POS 15

/** Power_PSD: Disable-Bit for Dynamic Power Adjustment (DPA) in VDSL.
    DPA does MAXSNRMus Showtime supervision with fine gains.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Power_PSD14_DPA_VDSL_DIS_MASK 0x4000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD14_DPA_VDSL_DIS_MASK.  */
#define HMH_8502_Power_PSD14_DPA_VDSL_DIS_POS 14

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD13_DIS_MASK 0x2000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD13_DIS_MASK.  */
#define HMH_8502_Power_PSD13_DIS_POS 13
/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD12_DIS_MASK 0x1000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD12_DIS_MASK.  */
#define HMH_8502_Power_PSD12_DIS_POS 12
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD12_DIS_MASK 0x1000u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD12_DIS_MASK.  */
#define HMH_8502_Power_PSD12_DIS_POS 12

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Disable-Bit for DS target margin reduction by 0.2dB in fixed rate
configurations (ADSL2/2+ only).
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Power_PSD11_DIS_MASK 0x0800u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Power_PSD: Bit offset of HMH_8502_Power_PSD11_DIS_MASK.  */
#define HMH_8502_Power_PSD11_DIS_POS 11
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD11_DIS_MASK 0x0800u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD11_DIS_MASK.  */
#define HMH_8502_Power_PSD11_DIS_POS 11

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD10_DIS_MASK 0x0400u
/** Power_PSD: Bit offset of HMH_8502_Power_PSD10_DIS_MASK.  */
#define HMH_8502_Power_PSD10_DIS_POS 10

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Disable-Bit for 2nd training on long loops (ADSL only).
Disables optional second training on long loops.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Power_PSD9_DIS_MASK 0x0200u
/** Bit offset of HMH_8502_Power_PSD9_DIS_MASK. */
#define HMH_8502_Power_PSD9_DIS_POS 9
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD9_DIS_MASK 0x0200u
/** Bit offset of HMH_8502_Power_PSD9_DIS_MASK. */
#define HMH_8502_Power_PSD9_DIS_POS 9

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
      /* FW shall always work as if enabled */
/** Power_PSD:  Disable bit for Improved PSD Ceiling Method (VDSL only).
See description of @ref HMH_8502_Power_PSD8_NEWCEIL_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Power_PSD8_NEWCEIL_DIS_MASK 0x0100u
/** Bit offset of HMH_8502_Power_PSD8_NEWCEIL_DIS_MASK. */
#define HMH_8502_Power_PSD8_NEWCEIL_DIS_POS 8
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD8_DIS_MASK 0x0100u
/** Bit offset of HMH_8502_Power_PSD8_DIS_MASK. */
#define HMH_8502_Power_PSD8_DIS_POS 8

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Disable-Bit for Margin-Ceiling (ADSL1 only).
See description of @ref HMH_8502_Power_PSD7_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Power_PSD7_DIS_MASK 0x0080u
/** Bit offset of HMH_8502_Power_PSD7_DIS_MASK. */
#define HMH_8502_Power_PSD7_DIS_POS 7
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD7_DIS_MASK 0x0080u
/** Bit offset of HMH_8502_Power_PSD7_DIS_MASK. */
#define HMH_8502_Power_PSD7_DIS_POS 7

/** Power_PSD: Disable-Bit for Tx PSD Scaling.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Power_PSD6_DIS_MASK 0x0040u
/** Bit offset of HMH_8502_Power_PSD6_DIS_MASK. */
#define HMH_8502_Power_PSD6_DIS_POS 6

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Disable-Bit for Carrier Masking US from Tssi Message in ADSL2x.
See description of @ref HMH_8502_Power_PSD5_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL2/2+)
*/
#define HMH_8502_Power_PSD5_DIS_MASK 0x0020u
/** Bit offset of HMH_8502_Power_PSD5_DIS_MASK. */
#define HMH_8502_Power_PSD5_DIS_POS 5
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD5_DIS_MASK 0x0020u
/** Bit offset of HMH_8502_Power_PSD5_DIS_MASK. */
#define HMH_8502_Power_PSD5_DIS_POS 5

/** Power_PSD: Disable-Bit for (additional) usage of tones 1-32 in ADSL1/2/2+ Anx B.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0 (ADSL1/2/2+ AnxB)
*/
#define HMH_8502_Power_PSD4_DIS_MASK 0x0010u
/** Bit offset of HMH_8502_Power_PSD4_DIS_MASK. */
#define HMH_8502_Power_PSD4_DIS_POS 4

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Disable-Bit for US PSD Shape Support for Annex J/M (ADSL2/2+ only).
See description of @ref HMH_8502_Power_PSD3_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL2/2+)
*/
#define HMH_8502_Power_PSD3_DIS_MASK 0x0008u
/** Bit offset of HMH_8502_Power_PSD3_DIS_MASK. */
#define HMH_8502_Power_PSD3_DIS_POS 3
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD3_DIS_MASK 0x0008u
/** Bit offset of HMH_8502_Power_PSD3_DIS_MASK. */
#define HMH_8502_Power_PSD3_DIS_POS 3

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Disable-Bit for PCB Correction (ADSL only).
See description of @ref HMH_8502_Power_PSD2_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0 (ADSL)
*/
#define HMH_8502_Power_PSD2_DIS_MASK 0x0004u
/** Bit offset of HMH_8502_Power_PSD2_DIS_MASK. */
#define HMH_8502_Power_PSD2_DIS_POS 2
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD2_DIS_MASK 0x0004u
/** Bit offset of HMH_8502_Power_PSD2_DIS_MASK. */
#define HMH_8502_Power_PSD2_DIS_POS 2

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Disable-Bit for Power-Ceiling (ADSL1 only).
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL1)
*/
#define HMH_8502_Power_PSD1_DIS_MASK 0x0002u
/** Bit offset of HMH_8502_Power_PSD1_DIS_MASK. */
#define HMH_8502_Power_PSD1_DIS_POS 1
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD1_DIS_MASK 0x0002u
/** Bit offset of HMH_8502_Power_PSD1_DIS_MASK. */
#define HMH_8502_Power_PSD1_DIS_POS 1

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Power_PSD: Disable-Bit for High-Pass Filter (ADSL2+ CO only).
See description of @ref HMH_8502_Power_PSD0_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL2+)
*/
#define HMH_8502_Power_PSD0_DIS_MASK 0x0001u
/** Bit offset of HMH_8502_Power_PSD0_DIS_MASK. */
#define HMH_8502_Power_PSD0_DIS_POS 0
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Power_PSD0_DIS_MASK 0x0001u
/** Bit offset of HMH_8502_Power_PSD0_DIS_MASK. */
#define HMH_8502_Power_PSD0_DIS_POS 0

/*===================   UP4  start ===========================================================*/
/** Param_D: Reserved (internal: constellation-size in VDSL)
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Param_D15_ENA_MASK 0x8000u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Param_D: Bit offset of HMH_8502_Param_D15_ENA_MASK.  */
#define HMH_8502_Param_D15_ENA_POS 15

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
      /* FW shall always work as if enabled */
/** Param_D: Reserved (internal: optimized MTBE behaviour in ADSLx)
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Param_D14_ENA_MASK 0x4000u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Param_D: Bit offset of HMH_8502_Param_D14_ENA_MASK.  */
#define HMH_8502_Param_D14_ENA_POS 14
#endif /* Not for RIGEL ... */

/** Param_D: Reserved. */
#define HMH_8502_Param_D14_ENA_MASK 0x4000u
/** Param_D: Bit offset of HMH_8502_Param_D14_ENA_MASK.  */
#define HMH_8502_Param_D14_ENA_POS 14

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Param_D: Enable-Bit for Clear EOC in ADSL1.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1 (ADSL1)
*/
#define HMH_8502_Param_D13_ENA_MASK 0x2000u
/** Param_D: Bit offset of HMH_8502_Param_D13_ENA_MASK.  */
#define HMH_8502_Param_D13_ENA_POS 13
#endif /* Not for RIGEL ... */

/** Param_D: Reserved. */
#define HMH_8502_Param_D13_ENA_MASK 0x2000u
/** Param_D: Bit offset of HMH_8502_Param_D13_ENA_MASK.  */
#define HMH_8502_Param_D13_ENA_POS 13

/** Param_D: Enable-Bit for RX Calibration Test (ADSL only).
If enabled it configures the FW for upstream calibration measurement test.
With a following link training up to showtime, configuration data for
@ref _MSG_CMD_DELT_CALIBRATION_RX_SET_ can be gathered (which also needs to be
processed through a special calculation first). This procedure might be required
if e.g. Annex B FW is operated on an Annex A HW platform.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0 (ADSL)
*/
#define HMH_8502_Param_D12_ENA_MASK 0x1000u
/** Param_D: Bit offset of HMH_8502_Param_D12_ENA_MASK.  */
#define HMH_8502_Param_D12_ENA_POS 12

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Param_D: Enable-Bit for Strict Compliance (ADSL only).
If strict compliance is disabled ATU-C may deviate slightly from a strictly
standard compliant behaviour; this is currently utilizing the non-standard
data modulation on pilot.

\li 1: Enabled
\li 0: No Effect
\li Default Value: 1 (ADSL)
*/
#define HMH_8502_Param_D11_ENA_MASK 0x0800u
/** Param_D: Bit offset of HMH_8502_Param_D11_ENA_MASK.  */
#define HMH_8502_Param_D11_ENA_POS 11
#endif /* Not for RIGEL ... */

/** Param_D: Reserved. */
#define HMH_8502_Param_D11_ENA_MASK 0x0800u
/** Param_D: Bit offset of HMH_8502_Param_D11_ENA_MASK.  */
#define HMH_8502_Param_D11_ENA_POS 11

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Param_D: Enable-Bit for "TTX-Immunity" (ADSL only).
"TTX Immunity" prevents the overload of the analog-to-digital convertor of GEMINAX-A(0)
in case of TTX pulses (billing pulses) from the POTS network. It is recommended to
enable "TTX Immunity" only in applications where TTX pulses are used. Data rate might be
affected on certain loops.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0 (ADSL)
*/
#define HMH_8502_Param_D10_ENA_MASK 0x0400u
/** Param_D: Bit offset of HMH_8502_Param_D10_ENA_MASK.  */
#define HMH_8502_Param_D10_ENA_POS 10
#endif /* Not for RIGEL ... */

/** Param_D: Reserved. */
#define HMH_8502_Param_D10_ENA_MASK 0x0400u
/** Param_D: Bit offset of HMH_8502_Param_D10_ENA_MASK.  */
#define HMH_8502_Param_D10_ENA_POS 10

/** Param_D: Reserved.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Param_D9_ENA_MASK 0x0200u
/** Bit offset of HMH_8502_Param_D9_ENA_MASK. */
#define HMH_8502_Param_D9_ENA_POS 9

/** Param_D: Enable-Bit for Showtime DEC Adaptation.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Param_D8_ENA_MASK 0x0100u
/** Bit offset of HMH_8502_Param_D8_ENA_MASK. */
#define HMH_8502_Param_D8_ENA_POS 8
/** Param_D: Enable-Bit for Interleaved tone reordering (VDSL only).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1 (VDSL)
*/
#define HMH_8502_Param_D7_ENA_MASK 0x0080u
/** Bit offset of HMH_8502_Param_D7_ENA_MASK. */
#define HMH_8502_Param_D7_ENA_POS 7
/** Param_D: Enable-Bit for Finegain control.
 If not enabled, finegains are set to 1.
 \li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Param_D6_ENA_MASK 0x0040u
/** Bit offset of HMH_8502_Param_D6_ENA_MASK. */
#define HMH_8502_Param_D6_ENA_POS 6
/** Param_D: Enable-Bit for Showtime SNR Update.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Param_D5_ENA_MASK 0x0020u
/** Bit offset of HMH_8502_Param_D5_ENA_MASK. */
#define HMH_8502_Param_D5_ENA_POS 5
/** Param_D: Enable-Bit for (S)FDQ Adaptation.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Param_D4_ENA_MASK 0x0010u
/** Bit offset of HMH_8502_Param_D4_ENA_MASK. */
#define HMH_8502_Param_D4_ENA_POS 4

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** Param_D: Reserved. */
#define HMH_8502_Param_D3_ENA_MASK 0x0008u
/** Param_D: Bit offset of HMH_8502_Param_D3_ENA_MASK.  */
#define HMH_8502_Param_D3_ENA_POS 3
/** Param_D: Reserved. */
#define HMH_8502_Param_D2_ENA_MASK 0x0004u
/** Param_D: Bit offset of HMH_8502_Param_D2_ENA_MASK.  */
#define HMH_8502_Param_D2_ENA_POS 2
/** Param_D: Reserved. */
#define HMH_8502_Param_D1_ENA_MASK 0x0002u
/** Param_D: Bit offset of HMH_8502_Param_D1_ENA_MASK.  */
#define HMH_8502_Param_D1_ENA_POS 1


/** Param_D: Enable-Bit for LOS Criteria Control (VDSL only).
Improved criteria that in addition connects the sef defect to the los defect.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1 (VDSL)
*/
#define HMH_8502_Param_D0_ENA_MASK 0x0001u
/** Bit offset of HMH_8502_Param_D0_ENA_MASK. */
#define HMH_8502_Param_D0_ENA_POS 0

/*===================   UP4  DIS start ===========================================================*/
#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Param_D: Reserved (internal: constellation-size in VDSL)
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Param_D15_DIS_MASK 0x8000u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Param_D: Bit offset of HMH_8502_Param_D15_DIS_MASK.  */
#define HMH_8502_Param_D15_DIS_POS 15
#endif /* Not for RIGEL ... */

/** Power_PSD: Reserved. */
#define HMH_8502_Param_D15_DIS_MASK 0x8000u
/** Param_D: Bit offset of HMH_8502_Param_D15_DIS_MASK.  */
#define HMH_8502_Param_D15_DIS_POS 15

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
      /* FW shall always work as if enabled */
/** Param_D: Reserved (internal: optimized MTBE behaviour in ADSLx)
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Param_D14_DIS_MASK 0x4000u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Param_D: Bit offset of HMH_8502_Param_D14_DIS_MASK.  */
#define HMH_8502_Param_D14_DIS_POS 14
#endif /* Not for RIGEL ... */

/** Param_D: Reserved. */
#define HMH_8502_Param_D14_DIS_MASK 0x4000u
/** Param_D: Bit offset of HMH_8502_Param_D14_DIS_MASK.  */
#define HMH_8502_Param_D14_DIS_POS 14

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Param_D: Disable-Bit for Clear EOC in ADSL1.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0 (ADSL1)
*/
#define HMH_8502_Param_D13_DIS_MASK 0x2000u
/** Param_D: Bit offset of HMH_8502_Param_D13_DIS_MASK.  */
#define HMH_8502_Param_D13_DIS_POS 13
#endif /* Not for RIGEL ... */

/** Param_D: Reserved. */
#define HMH_8502_Param_D13_DIS_MASK 0x2000u
/** Param_D: Bit offset of HMH_8502_Param_D13_DIS_MASK.  */
#define HMH_8502_Param_D13_DIS_POS 13


/** Param_D: Disable-Bit for RX Calibration Test (ADSL only).
See description of @ref HMH_8502_Param_D12_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL)
*/
#define HMH_8502_Param_D12_DIS_MASK 0x1000u
/** Param_D: Bit offset of HMH_8502_Param_D12_DIS_MASK.  */
#define HMH_8502_Param_D12_DIS_POS 12

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Param_D: Disable-Bit for Strict Compliance (ADSL only).
See description of @ref HMH_8502_Param_D11_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0 (ADSL)
*/
#define HMH_8502_Param_D11_DIS_MASK 0x0800u
/** Param_D: Bit offset of HMH_8502_Param_D11_DIS_MASK.  */
#define HMH_8502_Param_D11_DIS_POS 11
#endif /* Not for RIGEL ... */

/** Param_D: Reserved. */
#define HMH_8502_Param_D11_DIS_MASK 0x0800u
/** Param_D: Bit offset of HMH_8502_Param_D11_DIS_MASK.  */
#define HMH_8502_Param_D11_DIS_POS 11

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** Param_D: Disable-Bit for "TTX-Immunity" (ADSL only).
See description of @ref HMH_8502_Param_D10_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1 (ADSL)
*/
#define HMH_8502_Param_D10_DIS_MASK 0x0400u
/** Param_D: Bit offset of HMH_8502_Param_D10_DIS_MASK.  */
#define HMH_8502_Param_D10_DIS_POS 10
#endif /* Not for RIGEL ... */

/** Param_D: Reserved. */
#define HMH_8502_Param_D10_DIS_MASK 0x0400u
/** Param_D: Bit offset of HMH_8502_Param_D10_DIS_MASK.  */
#define HMH_8502_Param_D10_DIS_POS 10

/** Param_D: Reserved.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8502_Param_D9_DIS_MASK 0x0200u
/** Bit offset of HMH_8502_Param_D9_DIS_MASK. */
#define HMH_8502_Param_D9_DIS_POS 9

/** Param_D: Disable-Bit for Showtime DEC Adaptation.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Param_D8_DIS_MASK 0x0100u
/** Bit offset of HMH_8502_Param_D8_DIS_MASK. */
#define HMH_8502_Param_D8_DIS_POS 8
/** Param_D: Disable-Bit for Interleaved tone reordering (VDSL only).
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0 (VDSL)
*/
#define HMH_8502_Param_D7_DIS_MASK 0x0080u
/** Bit offset of HMH_8502_Param_D7_DIS_MASK. */
#define HMH_8502_Param_D7_DIS_POS 7
/** Param_D: Disable-Bit for Finegain control.
 If disabled, finegains are set to 1.
 \li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Param_D6_DIS_MASK 0x0040u
/** Bit offset of HMH_8502_Param_D6_DIS_MASK. */
#define HMH_8502_Param_D6_DIS_POS 6
/** Param_D: Disable-Bit for Showtime SNR Update.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Param_D5_DIS_MASK 0x0020u
/** Bit offset of HMH_8502_Param_D5_DIS_MASK. */
#define HMH_8502_Param_D5_DIS_POS 5
/** Param_D: Disable-Bit for (S)FDQ Adaptation.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Param_D4_DIS_MASK 0x0010u
/** Bit offset of HMH_8502_Param_D4_DIS_MASK. */
#define HMH_8502_Param_D4_DIS_POS 4

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#endif /* Not for RIGEL ... */

/** Param_D: Reserved. */
#define HMH_8502_Param_D3_DIS_MASK 0x0008u
/** Param_D: Bit offset of HMH_8502_Param_D3_DIS_MASK.  */
#define HMH_8502_Param_D3_DIS_POS 3
/** Param_D: Reserved. */
#define HMH_8502_Param_D2_DIS_MASK 0x0004u
/** Param_D: Bit offset of HMH_8502_Param_D2_DIS_MASK.  */
#define HMH_8502_Param_D2_DIS_POS 2
/** Param_D: Reserved. */
#define HMH_8502_Param_D1_DIS_MASK 0x0002u
/** Param_D: Bit offset of HMH_8502_Param_D1_DIS_MASK.  */
#define HMH_8502_Param_D1_DIS_POS 1

/** Param_D: Disable-Bit for LOS Criteria Control (VDSL only).
Improved criteria that in addition connects the sef defect to the los defect.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8502_Param_D0_DIS_MASK 0x0001u
/** Bit offset of HMH_8502_Param_D0_DIS_MASK. */
#define HMH_8502_Param_D0_DIS_POS 0
/*===================   UP5  start ===========================================================*/

/** Param_E: VDSL-CO Only Algorithm Control, Bits 3:0.
   HW Mode Selection (IFFT/FFT Size) by the VDSL2 FW.
   - @ref IFFT_ADSL_PP
   - @ref IFFT_VDSL
   - @ref IFFT_RETRAIN_ADSL_PP
   - @ref IFFT_US0A_RETRAIN_ADSL_PP
   - @ref IFFT_AUTOSELECT
   - Default Value: @ref IFFT_RETRAIN_ADSL_PP
   @note
   The mentioned ADSL modes refer to special HW modes of the VDSL FW, it
   is not about the ADSL FW!

*/
#define HMH_8502_VAC_MASK 0x000fu
/** Param_E: Bit offset of HMH_8502_VAC_MASK.  */
#define HMH_8502_VAC_POS 0


/*===================   UP6  start ===========================================================*/

/** Param_F: G.FAST-Only Algorithm Control, Bits 1:0.
    Maximum bit loading supported by the G.FAST transmitter.
    Values:
    -  0: 12-Bit
    -  1: 13-Bit
    -  2: 14-Bit
    - Default Value: 2
*/
#define HMH_8502_MAXBL_MASK 0x0003u
/** Param_F: Bit offset of HMH_8502_MAXBL_MASK.  */
#define HMH_8502_MAXBL_POS 0


/** Controls certain functions of the chip set.

@note
-# The default values may be different for VDSL and ADSL.
-# There are separate Enable and Disable bits in adjacent 16-bit words for each
   control (except the last word "Param_E"). Writing a "1" to the bit positions
   either enables or disables the respective feature. Writing "0" does not cause
   any action. Since there are always two bit positions for each feature, it is
   possible to toggle single features on and off without taking care for the
   remaining bit positions.
*/
typedef struct
{
   /** IAC_Ena: Enable Mask. */
   T_HMH_ParaU16 IAC_Ena;
   /** IAC_Dis: Disable Mask. */
   T_HMH_ParaU16 IAC_Dis;
   /** Framing_Ena: Enable Mask. */
   T_HMH_ParaU16 Framing_Ena;
   /** Framing_Dis: Disable Mask. */
   T_HMH_ParaU16 Framing_Dis;
   /** PSD_Ena: Enable Mask. */
   T_HMH_ParaU16 PSD_Ena;
   /** PSD_Dis: Disable Mask. */
   T_HMH_ParaU16 PSD_Dis;
   /** Param_D_Ena: Enable Mask. */
   T_HMH_ParaU16 Param_D_Ena;
   /** Param_D_Dis: Disable Mask. */
   T_HMH_ParaU16 Param_D_Dis;
   /** Param_E (VDSL-CO only). */
   T_HMH_ParaU16 Param_E;
   /** Param_F (G.FAST only). */
   T_HMH_ParaU16 Param_F;
} T_HMH_CmdAlgorithmControlSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ALGORITHM_CONTROL_SET_ ACK_Algorithm_Control_Set
 *  @{
*/
/** Message ID for ACK_Algorithm_Control_Set.  */
#define HMH_ACK_ALGORITHM_CONTROL_SET 0x8502u
/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ALGORITHM_CONTROL_GET_ CMD_Algorithm_Control_Get
 *  @{
 */

/** Message ID for CMD_Algorithm_Control_Get.  */
#define HMH_CMD_ALGORITHM_CONTROL_GET 0x0502u

/** Message properties for CMD_Algorithm_Control_Get.  */
#define HMH_CMD_ALGORITHM_CONTROL_GET_EXTEND (HMH_CMD_ALGORITHM_CONTROL_GET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Reads back the values configured with CMD_Algorithm_Control_Set */
typedef struct
{
  /** Number of bytes to be read starting from the "Offset" provided in the message header.
   - Min. Value: 2D
   - Max. Value: 20D
   */
   T_HMH_ParaU16 NumRead;
} T_HMH_CmdAlgorithmControlGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ALGORITHM_CONTROL_GET_ ACK_Algorithm_Control_Get
 *  @{
 */

/** Message ID for AckAlgorithmControlGet.  */
#define HMH_ACK_ALGORITHM_CONTROL_GET 0x0502u

/** Provides the Algorithm Control Parameter Status information
    requested by CMD_Algorithm_Control_Get.
    Same format as @ref _MSG_CMD_ALGORITHM_CONTROL_SET_ (details see there).*/
typedef struct
{
   /** IAC_Ena: Enable Mask. */
   T_HMH_ParaU16 IAC_Ena;
   /** IAC_Dis: Disable Mask. */
   T_HMH_ParaU16 IAC_Dis;
   /** Framing_Ena: Enable Mask. */
   T_HMH_ParaU16 Framing_Ena;
   /** Framing_Dis: Disable Mask. */
   T_HMH_ParaU16 Framing_Dis;
   /** PSD_Ena: Enable Mask. */
   T_HMH_ParaU16 PSD_Ena;
   /** PSD_Dis: Disable Mask. */
   T_HMH_ParaU16 PSD_Dis;
   /** Param_D_Ena: Enable Mask. */
   T_HMH_ParaU16 Param_D_Ena;
   /** Param_D_Dis: Disable Mask. */
   T_HMH_ParaU16 Param_D_Dis;
   /** Param_E. */
   T_HMH_ParaU16 Param_E;
   /** Param_F. */
   T_HMH_ParaU16 Param_F;
} T_HMH_AckAlgorithmControlGet;

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_GHS_OPTIONS_SET_ CMD_Ghs_Options_Set
 *  @{
*/

/** Message ID for CMD_Ghs_Options_Set. */
#define HMH_CMD_GHS_OPTIONS_SET 0x8853u

/** Message properties for CMD_Ghs_Options_Set. */
#define HMH_CMD_GHS_OPTIONS_SET_EXTEND (HMH_CMD_GHS_OPTIONS_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)


/*===================   GHS Options ENA start ===========================================================*/
/** GhsOptions_Ena15: Reserved. */
#define HMH_8853_GHSOPT_A15_ENA_MASK 0x8000u
/** Bit offset of HMH_8853_GHSOPT_A15_ENA_MASK.  */
#define HMH_8853_GHSOPT_A15_ENA_POS 15
/** GhsOptions_Ena14: Reserved. */
#define HMH_8853_GHSOPT_A14_ENA_MASK 0x4000u
/** Bit offset of HMH_8853_GHSOPT_A14_ENA_MASK.  */
#define HMH_8853_GHSOPT_A14_ENA_POS 14
/** GhsOptions_Ena13: Reserved. */
#define HMH_8853_GHSOPT_A13_ENA_MASK 0x2000u
/** Bit offset of HMH_8853_GHSOPT_A13_ENA_MASK.  */
#define HMH_8853_GHSOPT_A13_ENA_POS 13
/** GhsOptions_Ena12: Reserved. */
#define HMH_8853_GHSOPT_A12_ENA_MASK 0x1000u
/** Bit offset of HMH_8853_GHSOPT_A12_ENA_MASK.  */
#define HMH_8853_GHSOPT_A12_ENA_POS 12
/** GhsOptions_Ena11: Reserved. */
#define HMH_8853_GHSOPT_A11_ENA_MASK 0x0800u
/** Bit offset of HMH_8853_GHSOPT_A11_ENA_MASK.  */
#define HMH_8853_GHSOPT_A1_ENA_POS 11

/** GhsOptions_Ena: Short CLR (ADSL-CPE only).
Enable bit for short CLR in ADSL1/2/2+ mode in G.HS CLR message.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8853_GHSOPT_SHORT_CLR_ENA_MASK 0x0400u
/** Bit offset of HMH_8853_GHSOPT_SHORT_CLR_ENA_MASK. */
#define HMH_8853_GHSOPT_SHORT_CLR_ENA_POS 10
/** GhsOptions_Ena: Transceiver ID.
Enables support for the "Transceiver ID" in G.HS to avoid false initialization
due to crosstalk from neighbouring lines.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8853_GHSOPT_TRXID_ENA_MASK 0x0200u
/** Bit offset of HMH_8853_GHSOPT_TRXID_ENA_MASK. */
#define HMH_8853_GHSOPT_TRXID_ENA_POS 9

/** GhsOptions_Ena: Reserved (internal:HS Power Boost).
\li 1: Enabled
\li 0: No Effect
 */
#define HMH_8853_GHSOPT_BOOST_ENA_MASK 0x0100u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Bit offset of HMH_8853_GHSOPT_BOOST_ENA_MASK. */
#define HMH_8853_GHSOPT_BOOST_ENA_POS 8

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** GhsOptions_Ena: Enable bit to Ignore Delimiting in Sent CLR Enable (ADSL-CO only).
If enabled the delimiting in a Sent CLR message in G.hs will be ignored in the first
Annex M/J/L submode octet and the two submode octets will be treated as one fix block.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8853_GHSOPT_IDR_ENA_MASK 0x0080u
/** Bit offset of HMH_8853_GHSOPT_IDR_ENA_MASK. */
#define HMH_8853_GHSOPT_IDR_ENA_POS 7
#endif /* Not for RIGEL ... */

/** GhsOptions_Ena: Reserved. */
#define HMH_8853_GHSOPT_IDR_ENA_MASK 0x0080u
/** Bit offset of HMH_8853_GHSOPT_IDR_ENA_MASK. */
#define HMH_8853_GHSOPT_IDR_ENA_POS 7

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** GhsOptions_Ena: Enable bit to Force US Mask in MS (ADSL-CO only).
   If enabled the CO configured Annex M/J upstream mask will be used in the HS mode
   select message independent from CPE's communicated capabilities.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
 */
#define HMH_8853_GHSOPT_FUM_ENA_MASK 0x0020u
/** Bit offset of HMH_8853_GHSOPT_FUM_ENA_MASK. */
#define HMH_8853_GHSOPT_FUM_ENA_POS 5
#endif /* Not for RIGEL ... */

/** GhsOptions_Ena: Reserved. */
#define HMH_8853_GHSOPT_FUM_ENA_MASK 0x0020u
/** Bit offset of HMH_8853_GHSOPT_FUM_ENA_MASK. */
#define HMH_8853_GHSOPT_FUM_ENA_POS 5

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** GhsOptions_Ena: Rate Check Suppression Enable (ADSL-CO only).
   Suppresses the data rate sanity check in G.hs, which can lead to GHS_DATARATE_ERROR.
   It is recommended to enable the suppression for fixed rate configurations
   with rates smaller than 96 kbit/s. The reason is that some CPEs have a rate
   setting, which limits the lowest fixed rates to 96kbps. Normally a CPE should not
   limit the central office side and has to set the reserved rate equal to the
   minimum rate.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8853_GHSOPT_RCS_ENA_MASK 0x0010u
/** Bit offset of HMH_8853_GHSOPT_RCS_ENA_MASK. */
#define HMH_8853_GHSOPT_RCS_ENA_POS 4
#endif /* Not for RIGEL ... */

/** GhsOptions_Ena: Reserved. */
#define HMH_8853_GHSOPT_RCS_ENA_MASK 0x0010u
/** Bit offset of HMH_8853_GHSOPT_RCS_ENA_MASK. */
#define HMH_8853_GHSOPT_RCS_ENA_POS 4

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** GhsOptions_Ena: DMT Fallback Suppression Enable (ADSL-CO only).
  Suppresses DMT Fallback mechanism in G.hs. Some CPEs have a DMT fallback mechanism
  implemented, i.e. an ADSL2/2+ capable CPE sends first a plain old DMT CLR message
  instead of the default multimode CLR message. This fallback mechanism is not
  standardized and therefore vendor dependent. If enabled the first received DMT
  CLR message will be rejected to avoid DMT links instead of ADSL2/2+ links in a
  multimode environment. In case of pure DMT modems, this leads to a double training.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8853_GHSOPT_FBS_ENA_MASK 0x0008u
/** Bit offset of HMH_8853_GHSOPT_FBS_ENA_MASK. */
#define HMH_8853_GHSOPT_FBS_ENA_POS 3
#endif /* Not for RIGEL ... */

/** GhsOptions_Ena: Reserved. */
#define HMH_8853_GHSOPT_FBS_ENA_MASK 0x0008u
/** Bit offset of HMH_8853_GHSOPT_FBS_ENA_MASK. */
#define HMH_8853_GHSOPT_FBS_ENA_POS 3


/** GhsOptions_Ena: Warm Start Enable.
This bit has to be set, if the warm start feature shall be enabled. If warm start
is enabled the request for CLR is bypassed, when the xTU-R starts handshake with
a MS message. This is a non-standardized warm start method. It is not specified
detailed in G.994.1. Allowed interpretation of G.994.1 warmstart feature is that
capability lists are only exchanged once and afterwards, handshake is directly
started with mode select.
A warm start indication is not given but can be detected by the shorter start time
in comparison with a cold start.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8853_GHSOPT_WS_ENA_MASK 0x0004u
/** Bit offset of HMH_8853_GHSOPT_WS_ENA_MASK. */
#define HMH_8853_GHSOPT_WS_ENA_POS 2
/** GhsOptions_Ena: Information Field Transmission Enable (CO only).
This bit has to be set if the transmission of information field handshake
parameters shall be enabled. The information field parameters are net data rate
up/downstream, data flow characteristics up/downstream and splitter information xTU-R/C.
These parameters are of informative nature and do not imply any requirements on
the net data rate or latency during data mode. Binding parameters will be transmitted
at other fields as e.g. Net_max, Net_min in standard information field NPar(3).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8853_GHSOPT_IF_ENA_MASK 0x0002u
/** Bit offset of HMH_8853_GHSOPT_IF_ENA_MASK. */
#define HMH_8853_GHSOPT_IF_ENA_POS 1
/** GhsOptions_Ena: Silent Indication Enable (CO only).
If the silent period is enabled the counter part xTU-R is requested to go into
silence for 1 minute. After the silent period the xTU-R starts again with handshake
or it can be waked up by the xTU-C with the xTU-C initiated startup.
see table D.2/G.992.3(R-INIT/HS) and table 10/G.994.1.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8853_GHSOPT_SI_ENA_MASK 0x0001u
/** Bit offset of HMH_8853_GHSOPT_SI_ENA_MASK. */
#define HMH_8853_GHSOPT_SI_ENA_POS 0

/*===================   GHS Options DIS start ===========================================================*/

/** GhsOptions_Dis15: Reserved. */
#define HMH_8853_GHSOPT_A15_DIS_MASK 0x8000u
/** Bit offset of HMH_8853_GHSOPT_A15_DIS_MASK.  */
#define HMH_8853_GHSOPT_A15_DIS_POS 15
/** GhsOptions_Dis14: Reserved. */
#define HMH_8853_GHSOPT_A14_DIS_MASK 0x4000u
/** Bit offset of HMH_8853_GHSOPT_A14_DIS_MASK.  */
#define HMH_8853_GHSOPT_A14_DIS_POS 14
/** GhsOptions_Dis13: Reserved. */
#define HMH_8853_GHSOPT_A13_DIS_MASK 0x2000u
/** Bit offset of HMH_8853_GHSOPT_A13_DIS_MASK.  */
#define HMH_8853_GHSOPT_A13_DIS_POS 13
/** GhsOptions_Dis12: Reserved. */
#define HMH_8853_GHSOPT_A12_DIS_MASK 0x1000u
/** Bit offset of HMH_8853_GHSOPT_A12_DIS_MASK.  */
#define HMH_8853_GHSOPT_A12_DIS_POS 12
/** GhsOptions_Dis11: Reserved. */
#define HMH_8853_GHSOPT_A11_DIS_MASK 0x0800u
/** Bit offset of HMH_8853_GHSOPT_A11_DIS_MASK.  */
#define HMH_8853_GHSOPT_A11_DIS_POS 11

/** GhsOptions_Dis: Short CLR (ADSL-CPE only).
Disable bit for short CLR in ADSL1/2/2+ mode in G.HS CLR message.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8853_GHSOPT_SHORT_CLR_DIS_MASK 0x0400u
/** Bit offset of HMH_8853_GHSOPT_SHORT_CLR_DIS_MASK. */
#define HMH_8853_GHSOPT_SHORT_CLR_DIS_POS 10

/** GhsOptions_Dis: Disable bit for Transceiver ID.
See description of @ref HMH_8853_GHSOPT_TRXID_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8853_GHSOPT_TRXID_DIS_MASK 0x0200u
/** Bit offset of HMH_8853_GHSOPT_TRXID_DIS_MASK. */
#define HMH_8853_GHSOPT_TRXID_DIS_POS 9

/** GhsOptions_Dis: Reserved (internal:HS Power Boost).
\li 1: Disabled
\li 0: No Effect
 */
#define HMH_8853_GHSOPT_BOOST_DIS_MASK 0x0100u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Bit offset of HMH_8853_GHSOPT_BOOST_DIS_MASK. */
#define HMH_8853_GHSOPT_BOOST_DIS_POS 8

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** GhsOptions_Dis: Disable bit to Ignore Delimiting in Sent CLR Enable (ADSL-CO only).
See description of @ref HMH_8853_GHSOPT_IDR_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8853_GHSOPT_IDR_DIS_MASK 0x0080u
/** Bit offset of HMH_8853_GHSOPT_IDR_DIS_MASK. */
#define HMH_8853_GHSOPT_IDR_DIS_POS 7
#endif /* Not for RIGEL ... */

/** GhsOptions_Dis: Reserved. */
#define HMH_8853_GHSOPT_IDR_DIS_MASK 0x0080u
/** Bit offset of HMH_8853_GHSOPT_IDR_DIS_MASK. */
#define HMH_8853_GHSOPT_IDR_DIS_POS 7

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** GhsOptions_Dis: Disable bit to Force US Mask in MS (ADSL-CO only).
See description of @ref HMH_8853_GHSOPT_FUM_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8853_GHSOPT_FUM_DIS_MASK 0x0020u
/** Bit offset of HMH_8853_GHSOPT_FUM_DIS_MASK. */
#define HMH_8853_GHSOPT_FUM_DIS_POS 5
#endif /* Not for RIGEL ... */

/** GhsOptions_Dis: Reserved. */
#define HMH_8853_GHSOPT_FUM_DIS_MASK 0x0020u
/** Bit offset of HMH_8853_GHSOPT_FUM_DIS_MASK. */
#define HMH_8853_GHSOPT_FUM_DIS_POS 5

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** GhsOptions_Dis: Rate Check Suppression Disable (ADSL-CO only).
See description of @ref HMH_8853_GHSOPT_RCS_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8853_GHSOPT_RCS_DIS_MASK 0x0010u
/** Bit offset of HMH_8853_GHSOPT_RCS_DIS_MASK. */
#define HMH_8853_GHSOPT_RCS_DIS_POS 4
#endif /* Not for RIGEL ... */

/** GhsOptions_Dis: Reserved. */
#define HMH_8853_GHSOPT_RCS_DIS_MASK 0x0010u
/** Bit offset of HMH_8853_GHSOPT_RCS_DIS_MASK. */
#define HMH_8853_GHSOPT_RCS_DIS_POS 4

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** GhsOptions_Dis: DMT Fallback Suppression Disable (ADSL-CO only).
See description of @ref HMH_8853_GHSOPT_FBS_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8853_GHSOPT_FBS_DIS_MASK 0x0008u
/** Bit offset of HMH_8853_GHSOPT_FBS_DIS_MASK. */
#define HMH_8853_GHSOPT_FBS_DIS_POS 3
#endif /* Not for RIGEL ... */

/** GhsOptions_Dis: Reserved. */
#define HMH_8853_GHSOPT_FBS_DIS_MASK 0x0008u
/** Bit offset of HMH_8853_GHSOPT_FBS_DIS_MASK. */
#define HMH_8853_GHSOPT_FBS_DIS_POS 3
#
/** GhsOptions_Dis: Warm Start Disable.
See description of @ref HMH_8853_GHSOPT_WS_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8853_GHSOPT_WS_DIS_MASK 0x0004u
/** Bit offset of HMH_8853_GHSOPT_WS_DIS_MASK. */
#define HMH_8853_GHSOPT_WS_DIS_POS 2
/** GhsOptions_Dis: Information Field Transmission Disable (CO only).
See description of @ref HMH_8853_GHSOPT_IF_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8853_GHSOPT_IF_DIS_MASK 0x0002u
/** Bit offset of HMH_8853_GHSOPT_IF_DIS_MASK. */
#define HMH_8853_GHSOPT_IF_DIS_POS 1
/** GhsOptions_Dis: Silent Indication Disable (CO only).
See description of @ref HMH_8853_GHSOPT_SI_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8853_GHSOPT_SI_DIS_MASK 0x0001u
/** Bit offset of HMH_8853_GHSOPT_SI_DIS_MASK. */
#define HMH_8853_GHSOPT_SI_DIS_POS 0
/*===================   GHS Options DIS end ===========================================================*/


/** Configures options for the handshake phase.

   @note
   See note in @ref _MSG_CMD_OPERATION_OPTIONS_SET_ about the usage of the Enable/Disable bits.
*/
typedef struct
{
   /** GhsOptions_Ena.
       Bitmap, description starting at @ref HMH_8853_GHSOPT_A15_ENA_MASK.
   */
   T_HMH_ParaU16 GhsOptions_Ena;
   /** GhsOptions_Dis.
       Bitmap, description starting at @ref HMH_8853_GHSOPT_A15_DIS_MASK.
   */
   T_HMH_ParaU16 GhsOptions_Dis;
} T_HMH_CmdGhsOptionsSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_GHS_OPTIONS_SET_ ACK_Ghs_Options_Set

 *  @{
 */
/** Message ID for ACK_Ghs_Options_Set. */
#define HMH_ACK_GHS_OPTIONS_SET 0x8853u
/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_OPERATION_OPTIONS_SET_ CMD_Operation_Options_Set
 *  @{
 */


/** Message ID for CMD_Operation_Options_Set. */
#define HMH_CMD_OPERATION_OPTIONS_SET 0x8851u

/** Message properties for CMD_Operation_Options_Set. */
#define HMH_CMD_OPERATION_OPTIONS_SET_EXTEND (HMH_CMD_OPERATION_OPTIONS_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/*===================   UP ENA start  ===========================================================*/
/** OperOption_Ena: Enable bit for Disabling Excess Margin Reduction.
   (VDSL/ADSL-CO only) \n
    If set, the FW does not minimize the excess margin through fine gain
    adjustments.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8851_OOPT15_XS_MARGIN_RED_OFF_ENA_MASK 0x8000u
/** Bit offset of HMH_8851_OOPT15_XS_MARGIN_RED_OFF_ENA_MASK.  */
#define HMH_8851_OOPT15_XS_MARGIN_RED_OFF_ENA_POS 15

/** OperOption_Ena: Enable bit for RFI Bitloading Check (VDSL only).
    If enabled, the FW evaluates the relative depth of each RFI notch and depending
    on it allows or prevents bit loading inside this RFI band as a whole.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPT14_RFI_CHECK_ENA_MASK 0x4000u
/** Bit offset of HMH_8851_OOPT14_RFI_CHECK_ENA_MASK.  */
#define HMH_8851_OOPT14_RFI_CHECK_ENA_POS 14

/** OperOption_Ena: Enable bit for "TC Sync Unit" Generation (FTU-O/VTU-O only).
    (For future use. Not supported yet in RIGEL!)
    "TC Sync Units" are a sync status indication for external PAF bonding.
    Generation of EFM-TC-Sync information from the device to the network
    processor by means of a proprietary inband Ethernet packet.
    The TC Sync Unit is inserted only once per change between TC-Sync and TC-NoSync.
    The TC Sync Unit allows the network processor to quickly react on TC sync
    loss, for instance by stopping to send user data in downstream.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
 */
#define HMH_8851_OOPT13_ENA_MASK 0x2000u
/** Bit offset of HMH_8851_OOPT13_ENA_MASK.  */
#define HMH_8851_OOPT13_ENA_POS 13

/** OperOption_Ena: Enable bit for US Vectoring and US Vector-friendly Mode (VDSL-CPE only).
   (Section 7.3.1.13.5 of G.997.1)
   Enable bit for upstream G.993.5 Vectoring and G.993.5-friendly G.993.2 operation.
   If enabled and G.993.5 is the selected mode, then FEXT cancellation is done
   for both directions.
   If enabled and G.993.5-friendly G.993.2 operation is the selected mode, then
   Full G.993.5-friendly G.993.2 operation is done (both directions).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPT12_ENA_MASK 0x1000u
/** Bit offset of HMH_8851_OOPT12_ENA_MASK.  */
#define HMH_8851_OOPT12_ENA_POS 12

/** OperOption_Ena: Enable bit for FORCEINPus (VTU-O/ATU-C only).
   (Section 7.3.2.5 of G.997) \n
   If enabled, it forces the framing parameter calculation for upstream
   direction to be done as if no erasure decoding would be used (independent if
   it is actually on or off at CO).
   If disabled, the CO can determine its framing parameters for erasure
   decoding, provided it is actually enabled at its receiver (see @ref HMH_8851_OOPT10_ENA_MASK).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPT11_ENA_MASK 0x0800u
/** Bit offset of HMH_8851_OOPT11_ENA_MASK.  */
#define HMH_8851_OOPT11_ENA_POS 11
/** OperOption_Ena: Enable bit for FORCEINPds (VTU-O/ATU-C only).
   (Section 7.3.2.5 of G.997) \n
   If enabled, it forces the framing parameter calculation for downstream
   direction to be done as if no erasure decoding would be used (independent if
   it is actually on or off at the CPE).
   If disabled, the CPE side can determine its framing parameters for erasure
   decoding, provided it is supported and actually enabled at its receiver.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
 */
#define HMH_8851_OOPT10_ENA_MASK 0x0400u
/** Bit offset of HMH_8851_OOPT10_ENA_MASK. */
#define HMH_8851_OOPT10_ENA_POS 10

/** OperOption_Ena: Enable bit for NTR.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8851_OOPT9_ENA_MASK 0x0200u
/** Bit offset of HMH_8851_OOPT9_ENA_MASK. */
#define HMH_8851_OOPT9_ENA_POS 9

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** OperOption_Ena: Enable bit for PARR (ADSL only).
   Peak-to-Average-Ratio Reduction (PARR). The PARR function is to be used for
   applications with Tx-Power > 17 dBm.

\li 1: Enabled
\li 0: No Effect
\li Default Value: 0

   @note:
   - GEMINAX-V3:  ADSL1/2/2+.
   - VINAX-V3:    only for ADSL2+ Anx A
*/
#define HMH_8851_OOPT8_ENA_MASK 0x0100u
/** Bit offset of HMH_8851_OOPT8_ENA_MASK. */
#define HMH_8851_OOPT8_ENA_POS 8
#endif /* Not for RIGEL ... */

/** OperOption_Ena: Reserved. */
#define HMH_8851_OOPT8_ENA_MASK 0x0100u
/** Bit offset of HMH_8851_OOPT8_ENA_MASK. */
#define HMH_8851_OOPT8_ENA_POS 8


/** OperOption_Ena: Enable bit for Erasure Decoding (for VDSL/ADSL only).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1

@note
   If disabled, it always results in "no erasure" framing parameters for the
   receive direction, independent of FORCEINP.
*/
#define HMH_8851_OOPT7_ENA_MASK 0x0080u
/** Bit offset of HMH_8851_OOPT7_ENA_MASK. */
#define HMH_8851_OOPT7_ENA_POS 7

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** OperOption_Ena: Reserved. */
#define HMH_8851_OOPT6_ENA_MASK 0x0040u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Bit offset of HMH_8851_OOPT6_ENA_MASK. */
#define HMH_8851_OOPT6_ENA_POS 6
#endif /* Not for RIGEL ... */

/** OperOption_Ena: Reserved. */
#define HMH_8851_OOPT6_ENA_MASK 0x0040u
/** Bit offset of HMH_8851_OOPT6_ENA_MASK. */
#define HMH_8851_OOPT6_ENA_POS 6

/** OperOption_Ena: Enable bit for RxRef US Virtual Noise (VDSL-CO only).
   Receiver referred upstream "virtual noise"
   "VNX_Enable" corresponds to SNRM_MODE=3 and TXREFVNus is sent to the CPE with
   the O-SIGNATURE message.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0

   @note
   -# US virtual noise is used in any case if enabled here and does not
      require that the CPE supports it too.
   -# "Enabled" corresponds to SNRM_MODE=3 if TxRef US and DS virtual noise is
      disabled simultaneously. It corresponds to SNRM_MODE=4 if TxRef DS virtual
      noise is enabled and TxRef US virtual noise is disabled simultaneously.
*/
#define HMH_8851_OOPT5_ENA_MASK 0x0020u
/** Bit offset of HMH_8851_OOPT5_ENA_MASK. */
#define HMH_8851_OOPT5_ENA_POS 5
/** OperOption_Ena: Enable bit for TxRef US Virtual Noise (VDSL only).
   Transmitter referred upstream "virtual noise"
   "VNX_Enable" corresponds to SNRM_MODE=2 and TXREFVNus is sent to the CPE with
   the O-SIGNATURE message.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0

   @note
   US virtual noise is used in any case if enabled here and does not require
   that the CPE supports it too.
*/
#define HMH_8851_OOPT4_ENA_MASK 0x0010u
/** Bit offset of HMH_8851_OOPT4_ENA_MASK. */
#define HMH_8851_OOPT4_ENA_POS 4
/** OperOption_Ena: Enable bit for DS Virtual Noise Support (VDSL/ADSL only).
   The capabilities to support transmitter referred downstream "virtual noise" are
   exchanged during handshake. Only if both sides support it, it is actually used.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0

   @note
   In VDSL, the CO transmits the SNRM_MODE=2 and TXREFVNds to the CPE with the
   O-SIGNATURE message and DS virtual noise is switched on.
   Otherwise SNRM_MODE=1 is used for downstream direction.
*/
#define HMH_8851_OOPT3_ENA_MASK 0x0008u
/** Bit offset of HMH_8851_OOPT3_ENA_MASK. */
#define HMH_8851_OOPT3_ENA_POS 3
/** OperOption_Ena: Reserved. */
#define HMH_8851_OOPT2_ENA_MASK 0x0004u
/** Bit offset of HMH_8851_OOPT2_ENA_MASK. */
#define HMH_8851_OOPT2_ENA_POS 2
/** OperOption_Ena: Reserved. */
#define HMH_8851_OOPT1_ENA_MASK 0x0002u
/** Bit offset of HMH_8851_OOPT1_ENA_MASK. */
#define HMH_8851_OOPT1_ENA_POS 1
/** OperOption_Ena: Enable bit for Trellis.
Trellis Code Modulation for Receive Direction (Rx TCM).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1

@note
In ADSL2/2+ and VDSL2, Trellis is always receiver controlled.
*/
#define HMH_8851_OOPT0_ENA_MASK 0x0001u
/** Bit offset of HMH_8851_OOPT0_ENA_MASK. */
#define HMH_8851_OOPT0_ENA_POS 0

/*===================   UP  DIS start ===========================================================*/

/** OperOption_Dis: Disable bit for Disabling Excess Margin Reduction.
    (VDSL/ADSL-CO only) \n
    See description of @ref HMH_8851_OOPT15_XS_MARGIN_RED_OFF_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPT15_XS_MARGIN_RED_OFF_DIS_MASK 0x8000u
/** Bit offset of HMH_8851_OOPT15_XS_MARGIN_RED_OFF_DIS_MASK.  */
#define HMH_8851_OOPT15_XS_MARGIN_RED_OFF_DIS_POS 15

/** OperOption_Dis: Disable bit for "RFI Bitloading Check" (VDSL only).
    See description of @ref HMH_8851_OOPT14_RFI_CHECK_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8851_OOPT14_RFI_CHECK_DIS_MASK 0x4000u
/** Bit offset of HMH_8851_OOPT14_RFI_CHECK_DIS_MASK.  */
#define HMH_8851_OOPT14_RFI_CHECK_DIS_POS 14
/** OperOption_Dis: Disable bit for "TC Sync Unit" Generation (FTU-O/VTU-O only).
   See description of @ref HMH_8851_OOPT13_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
 */
#define HMH_8851_OOPT13_DIS_MASK 0x2000u
/** Bit offset of HMH_8851_OOPT13_DIS_MASK.  */
#define HMH_8851_OOPT13_DIS_POS 13
/** OperOption_Dis: Disable bit for upstream G.993.5 Vectoring and
    G.993.5-friendly G.993.2 operation (VDSL-CPE only).
    (Section 7.3.1.13.5 of G.997)
   
    See description of @ref HMH_8851_OOPT12_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8851_OOPT12_DIS_MASK 0x1000u
/** Bit offset of HMH_8851_OOPT12_DIS_MASK.  */
#define HMH_8851_OOPT12_DIS_POS 12

/** OperOption_Dis: Disable bit for FORCEINPus (VTU-O/ATU-C only).
(Section 7.3.2.5 of G.997) 

See description of @ref HMH_8851_OOPT11_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPT11_DIS_MASK 0x0800u
/** Bit offset of HMH_8851_OOPT11_DIS_MASK.  */
#define HMH_8851_OOPT11_DIS_POS 11
/** OperOption_Dis: Disable bit for FORCEINPds (VTU-O/ATU-C only).
See description of @ref HMH_8851_OOPT10_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
 */
#define HMH_8851_OOPT10_DIS_MASK 0x0400u
/** Bit offset of HMH_8851_OOPT10_DIS_MASK.  */
#define HMH_8851_OOPT10_DIS_POS 10

/** OperOption_Dis: Disable bit for NTR.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPT9_DIS_MASK 0x0200u
/** Bit offset of HMH_8851_OOPT9_DIS_MASK. */
#define HMH_8851_OOPT9_DIS_POS 9

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** OperOption_Dis: Disable bit for PARR.
See description of @ref HMH_8851_OOPT8_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPT8_DIS_MASK 0x0100u
/** Bit offset of HMH_8851_OOPT8_DIS_MASK. */
#define HMH_8851_OOPT8_DIS_POS 8
#endif /* Not for RIGEL ... */

/** OperOption_Dis: Reserved. */
#define HMH_8851_OOPT8_DIS_MASK 0x0100u
/** Bit offset of HMH_8851_OOPT8_DIS_MASK. */
#define HMH_8851_OOPT8_DIS_POS 8

/** OperOption_Dis: Disable bit for Erasure Decoding (for VDSL/ADSL only).
See description of @ref HMH_8851_OOPT7_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8851_OOPT7_DIS_MASK 0x0080u
/** Bit offset of HMH_8851_OOPT7_DIS_MASK. */
#define HMH_8851_OOPT7_DIS_POS 7

#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/** OperOption_Dis: Disable bit for concurrent OLR in upstream and downstream (VDSL only).
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8851_OOPT6_DIS_MASK 0x0040u

/** Bit offset of HMH_8851_OOPT6_DIS_MASK. */
#define HMH_8851_OOPT6_DIS_POS 6
#endif /* Not for RIGEL ... */

/** OperOption_Dis: Reserved. */
#define HMH_8851_OOPT6_DIS_MASK 0x0040u
/** Bit offset of HMH_8851_OOPT6_DIS_MASK. */
#define HMH_8851_OOPT6_DIS_POS 6

/** OperOption_Dis: Disable bit for RxRef US Virtual Noise (VDSL-CO only).
    See description of @ref HMH_8851_OOPT5_ENA_MASK.
*/
#define HMH_8851_OOPT5_DIS_MASK 0x0020u
/** Bit offset of HMH_8851_OOPT5_DIS_MASK. */
#define HMH_8851_OOPT5_DIS_POS 5
/** OperOption_Dis: Disable bit for TxRef US Virtual Noise (VDSL only).
See description of @ref HMH_8851_OOPT4_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPT4_DIS_MASK 0x0010u
/** Bit offset of HMH_8851_OOPT4_DIS_MASK. */
#define HMH_8851_OOPT4_DIS_POS 4
/** OperOption_Dis: Disable bit for DS Virtual Noise Support (VDSL/ADSL only).
See description of @ref HMH_8851_OOPT3_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPT3_DIS_MASK 0x0008u
/** Bit offset of HMH_8851_OOPT3_DIS_MASK. */
#define HMH_8851_OOPT3_DIS_POS 3
/** OperOption_Dis: Reserved. */
#define HMH_8851_OOPT2_DIS_MASK 0x0004u
/** Bit offset of HMH_8851_OOPT2_DIS_MASK. */
#define HMH_8851_OOPT2_DIS_POS 2
/** OperOption_Dis: Reserved. */
#define HMH_8851_OOPT1_DIS_MASK 0x0002u
/** Bit offset of HMH_8851_OOPT1_DIS_MASK. */
#define HMH_8851_OOPT1_DIS_POS 1
/** OperOption_Dis: Disable bit for Trellis.
Trellis Code Modulation for Receive Direction (Rx TCM).
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8851_OOPT0_DIS_MASK 0x0001u
/** Bit offset of HMH_8851_OOPT0_DIS_MASK. */
#define HMH_8851_OOPT0_DIS_POS 0

/*===================   OperOptionV_Ena ===========================================================*/
#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** OperOptionV_Ena: Enable bit for FDPS US (G.993.5 only).
Support for Frequency Dependent Pilot Sequence (FDPS) in upstream direction.

@note
Different than FDPS DS the FDPS US capability is indicated by CO and CPE during
G.HS and this bit configures the CO indication (CL). \n
If FDPS US is disabled through G.994.1 (MS), then the FDPS US descriptor will not
be included in the ITU-T G.993.5 parameter field B of O-SIGNATURE.
If FDPS US is enabled through G.994.1 (MS), then the FDPS US descriptor will
be included in the ITU-T G.993.5 parameter field B of O-SIGNATURE. Nevertheless,
its content is provided by the vectoring engine (IVE), which also here finally
decides if FDPS US is used or not.

\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8851_OOPTV1_FDPS_US_ENA_MASK 0x0004u
/** Bit offset of HMH_8851_OOPTV1_FDPS_US_ENA_MASK. */
#define HMH_8851_OOPTV1_FDPS_US_ENA_POS 2

/** OperOptionV_Ena: Enable bit for FDPS DS (G.993.5 only).
Support for Frequency Dependent Pilot Sequence (FDPS) in downstream direction.

@note
Decision on FDPS DS usage is done by the vectoring engine (IVE), which has to consider
this support bit. Only if enabled it could select to use FDPS DS. It is then indicated
with O-SIGNATURE to the CPE (not in G.HS).

\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8851_OOPTV1_FDPS_DS_ENA_MASK 0x0002u
/** Bit offset of HMH_8851_OOPTV1_FDPS_DS_ENA_MASK. */
#define HMH_8851_OOPTV1_FDPS_DS_ENA_POS 1

/** OperOptionV_Ena: Enable bit for "AnyVectoring" (VDSL only).
"AnyVectoring" is Lantiq's method to mitigate the crosstalk of non-vectored VDSL lines
into vectored lines in a system. It becomes effective only if this line must
be operated in non-vectored mode (because the CPE does not support vectoring).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8851_OOPTV0_ANYVECTOR_ENA_MASK 0x0001u
/** Bit offset of HMH_8851_OOPTV0_ANYVECTOR_ENA_MASK. */
#define HMH_8851_OOPTV0_ANYVECTOR_ENA_POS 0
#endif /* Not for RIGEL ... */

/*===================   OperOptionV_Dis start ===========================================================*/
#if 0 /* Not for RIGEL! Remove it from all other C/H Files. */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/** OperOptionV_Dis: Disable bit for FDPS US (VDSL only).
See description of @ref HMH_8851_OOPTV1_FDPS_US_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPTV1_FDPS_US_DIS_MASK 0x0004u
/** Bit offset of HMH_8851_OOPTV1_FDPS_US_DIS_MASK. */
#define HMH_8851_OOPTV1_FDPS_US_DIS_POS 2

/** OperOptionV_Dis: Disable bit for FDPS DS (VDSL only).
See description of @ref HMH_8851_OOPTV1_FDPS_DS_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPTV1_FDPS_DS_DIS_MASK 0x0002u
/** Bit offset of HMH_8851_OOPTV1_FDPS_DS_DIS_MASK. */
#define HMH_8851_OOPTV1_FDPS_DS_DIS_POS 1

/** OperOptionV_Dis: Disable bit for "AnyVectoring" (VDSL only).
See description of @ref HMH_8851_OOPTV0_ANYVECTOR_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8851_OOPTV0_ANYVECTOR_DIS_MASK 0x0001u
/** Bit offset of HMH_8851_OOPTV0_ANYVECTOR_DIS_MASK. */
#define HMH_8851_OOPTV0_ANYVECTOR_DIS_POS 0
#endif /* Not for RIGEL ... */

/* Start: To be deleted after removal from all other C/H Files */
#define HMH_8851_OOPTV1_OP_VECTOR1_EXT_TIMEOUT_ENA_MASK  0x0010u
#define HMH_8851_OOPTV1_OP_VECTOR1_EXT_TIMEOUT_ENA_POS 4
#define HMH_8851_OOPTV1_OP_VECTOR1_FLAG_ONLY_ENA_MASK 0x0008u
#define HMH_8851_OOPTV1_OP_VECTOR1_FLAG_ONLY_ENA_POS 3
#define HMH_8851_OOPTV1_FDPS_US_ENA_MASK 0x0004u
#define HMH_8851_OOPTV1_FDPS_US_ENA_POS 2
#define HMH_8851_OOPTV1_FDPS_DS_ENA_MASK 0x0002u
#define HMH_8851_OOPTV1_FDPS_DS_ENA_POS 1
#define HMH_8851_OOPTV0_ANYVECTOR_ENA_MASK 0x0001u
#define HMH_8851_OOPTV0_ANYVECTOR_ENA_POS 0

#define HMH_8851_OOPTV1_OP_VECTOR1_EXT_TIMEOUT_DIS_MASK  0x0010u
#define HMH_8851_OOPTV1_OP_VECTOR1_EXT_TIMEOUT_DIS_POS 4
#define HMH_8851_OOPTV1_OP_VECTOR1_FLAG_ONLY_DIS_MASK 0x0008u
#define HMH_8851_OOPTV1_OP_VECTOR1_FLAG_ONLY_DIS_POS 3
#define HMH_8851_OOPTV1_FDPS_US_DIS_MASK 0x0004u
#define HMH_8851_OOPTV1_FDPS_US_DIS_POS 2
#define HMH_8851_OOPTV1_FDPS_DS_DIS_MASK 0x0002u
#define HMH_8851_OOPTV1_FDPS_DS_DIS_POS 1
#define HMH_8851_OOPTV0_ANYVECTOR_DIS_MASK 0x0001u
#define HMH_8851_OOPTV0_ANYVECTOR_DIS_POS 0
/* End: To be deleted after removal from all other C/H Files */


/** Configures operation options in a DSL mode specific way (ADSL and VDSL).

@note
-# The default values may be different for VDSL and ADSL.
-# There are separate Enable and Disable bits in adjacent 16-bit words for each
   control. Writing a "1" to the bit positions either enables or disables the
   respective feature. Writing "0" does not cause any action. Since there are
   always two bit positions for each feature, it is possible to toggle single
   features on and off without taking care for the remaining bit positions.
*/
typedef struct
{
   /** OperOption_Ena: Enable Mask. */
   T_HMH_ParaU16 OperOption_Ena;
   /** OperOption_Dis: Disable Mask. */
   T_HMH_ParaU16 OperOption_Dis;
   /* Start: To be deleted after removal from all other C/H Files */
   /** OperOptionV_Ena: Enable Mask. */
   T_HMH_ParaU16 OperOptionV_Ena;
   /** OperOptionV_Dis: Disable Mask. */
   T_HMH_ParaU16 OperOptionV_Dis;
/* End: To be deleted after removal from all other C/H Files */
 } T_HMH_CmdOperationOptionsSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_OPERATION_OPTIONS_SET_ ACK_Operation_Options_Set
 *  @{
*/
/** Message ID for ACK_Operation_Options_Set.  */
#define HMH_ACK_OPERATION_OPTIONS_SET 0x8851u
/** @} */

 /*==============================================================================*/
 /*===================== Command border =========================================*/
 /*==============================================================================*/
 /** @addtogroup _MSG_CMD_FAST_OPERATION_OPTIONS_SET_ CMD_FAST_Operation_Options_Set
  *  @{
  */

 /** Message ID for CMD_FAST_Operation_Options_Set. */
 #define HMH_CMD_FAST_OPERATION_OPTIONS_SET 0x8F21u

 /** Message properties for CMD_FAST_Operation_Options_Set. */
 #define HMH_CMD_FAST_OPERATION_OPTIONS_SET_EXTEND (HMH_CMD_FAST_OPERATION_OPTIONS_SET | PROP_FAST | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

 /*===================   UP ENA start  ===========================================================*/
 /** OperOptionF_Ena: Reserved. */
 #define HMH_8F21_OOPT2_ENA_MASK 0x0004u
 /** Bit offset of HMH_8F21_OOPT2_ENA_MASK. */
 #define HMH_8F21_OOPT2_ENA_POS 2

 /** OperOptionF_Ena: Enable bit for "Injection of Idle/Quiet symbols" support.
 If bit is enabled, the transmitter PMD layer is allowed to insert Idle/Quiet symbols on
  TBudget symbols during NOI symbols (if IDF=0) and during DOI symbols (irrespective of IDF) for symbols carrying
 DummyDTUs. It also configures the IdleSymbol Detection and the DTU scheduling mechanism
  at TX IPTC side which ensures that, once one dummy DTUs is detected, only dummy DTUs
  are send till the end of the current logicalFrame.
 If bit in not set, dummyDTUs and NormalDTUs can be transmitted at any TX symbol position
 The LogicalFrame and Idle/Quiet symbols are never injected by the PMD layer in TBudget symbols

 \li 1: Enabled
 \li 0: No Effect
 \li Default Value: 0
 */
 #define HMH_8F21_OOPT1_INJECT_IDLE_SYM_ENA_MASK 0x0002u
 /** Bit offset of HMH_8F21_OOPT1_INJECT_IDLE_SYM_ENA_MASK. */
 #define HMH_8F21_OOPT1_INJECT_IDLE_SYM_ENA_POS 1


 /** OperOptionF_Ena: Enable bit for "Full DRRus" support (FTU-R only).
 "Full DRRus" means DRRus according to G.9701 Amd1: The CPE Transceiver retrieves
 Dynamic Resource Reports (DRRs) of the upstream flow from the layer 2+ and
 forwards them to the DRA entity at the DPU via RMCus.
 If "Full DRRus" support is not switched on, a simplified DRRus handling is done
 where the CPE transceiver itself derives the DRRus reports locally itself and
 forwards them to the via RMCus to the DPU.

 \li 1: Enabled
 \li 0: No Effect
 \li Default Value: 0
 */
 #define HMH_8F21_OOPT0_DRR_FULL_ENA_MASK 0x0001u
 /** Bit offset of HMH_8F21_OOPT0_DRR_FULL_ENA_MASK. */
 #define HMH_8F21_OOPT0_DRR_FULL_ENA_POS 0

 /*===================   UP  DIS start ===========================================================*/

 /** OperOptionF_Dis: Reserved. */
 #define HMH_8F21_OOPT2_DIS_MASK 0x0004u
 /** Bit offset of HMH_8F21_OOPT2_DIS_MASK. */
 #define HMH_8F21_OOPT2_DIS_POS 2

 /** OperOptionF_Dis: Disable bit for "Injection of Idle/Quiet symbols" support.
 If set, no idleSymbol will be injected. See description at
 @ref HMH_8F21_OOPT1_INJECT_IDLE_SYM_ENA_MASK.

 \li 1: Disabled
 \li 0: No Effect
 \li Default Value: 1
 */
 #define HMH_8F21_OOPT1_INJECT_IDLE_SYM_DIS_MASK 0x0002u
 /** Bit offset of HMH_8F21_OOPT1_INJECT_IDLE_SYM_DIS_MASK. */
 #define HMH_8F21_OOPT1_INJECT_IDLE_SYM_DIS_POS 1

 /** OperOptionF_Dis: Disable bit for "Full DRRus" support (FTU-R only).
 If set, the simplified DRRus handling is selected. See description at
 @ref HMH_8F21_OOPT0_DRR_FULL_ENA_MASK.

 \li 1: Disabled
 \li 0: No Effect
 \li Default Value: 1
 */
 #define HMH_8F21_OOPT0_DRR_FULL_DIS_MASK 0x0001u
 /** Bit offset of HMH_8F21_OOPT0_DRR_FULL_DIS_MASK. */
 #define HMH_8F21_OOPT0_DRR_FULL_DIS_POS 0

 /** Configures operation options for G.FAST.

 @note
 -# There are separate Enable and Disable bits in adjacent 16-bit words for each
    control. Writing a "1" to the bit positions either enables or disables the
    respective feature. Writing "0" does not cause any action. Since there are
    always two bit positions for each feature, it is possible to toggle single
    features on and off without taking care for the remaining bit positions.
 */
 typedef struct
 {
    /** OperOption_Ena: Enable Mask. */
    T_HMH_ParaU16 OperOptionF_Ena;
    /** OperOption_Dis: Disable Mask. */
    T_HMH_ParaU16 OperOptionF_Dis;
  } T_HMH_CmdFastOperationOptionsSet;

 /** @} */

 /*==============================================================================*/
 /*===================== Command border =========================================*/
 /*==============================================================================*/
 /** @addtogroup _MSG_ACK_FAST_OPERATION_OPTIONS_SET_ ACK_FAST_Operation_Options_Set
  *  @{
 */
 /** Message ID for ACK_FAST_Operation_Options_Set.  */
 #define HMH_ACK_FAST_OPERATION_OPTIONS_SET 0x8F21u
 /** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_INTEROP_CONFIG_SET_ CMD_Interop_Config_Set
 *  @{
 */

/** Message ID for CMD_Interop_Config_Set. */
#define HMH_CMD_INTEROP_CONFIG_SET 0x8852u

/** Message properties for CMD_Interop_Config_Set. */
#define HMH_CMD_INTEROP_CONFIG_SET_EXTEND (HMH_CMD_INTEROP_CONFIG_SET | PROP_VDSL |PROP_ADSL | PROP_V3_X | PROP_IDLE)

/*===================   UP ENA start ===========================================================*/
/** InteropConfig_Ena15: Reserved. */
#define HMH_8852_IOPCONF_A15_ENA_MASK 0x8000u
/** Bit offset of HMH_8852_IOPCONF_A15_ENA_MASK.  */
#define HMH_8852_IOPCONF_A15_ENA_POS 15
/** InteropConfig_Ena14: Enable bit for suppressing DS-Bitswap Rejects for BDCM based xTU-R.
There are Broadcom CPEs which drop the link on rejected downstream bitswap requests.
If enabled, we do not send a reject msg but instead let the CPE timeout on its request.
(Tests confirmed the link-drop behaviour is then strongly improved.)

\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A14_ENA_MASK 0x4000u
/** Bit offset of HMH_8852_IOPCONF_A14_ENA_MASK.  */
#define HMH_8852_IOPCONF_A14_ENA_POS 14
/** InteropConfig_Ena: Enable bit for extended US RFI band edges for BDCM based CPEs (VDSL only).
If enabled, the configured US RFI band edges are extended by +/- 15 tones in
the computation of Virtual Noise (see note). The IOP workaround takes effect
only if a BDCM based VTU-R has been detected in handshake.

@note
Broadcom CPEs themselves extend the US RFI band edges by +/- 15 tones.
If RFI and Rx/Tx Ref Virtual Noise (VN) are simultaneously configured, the
protection margin provided by virtual noise is not applied on the extended RFI
tones and link drops are observed when real noise is injected. To avoid this,
the US RFI bands are assumed +/- 15 tones wider in the SNR calculation with VN.

\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A13_ENA_MASK 0x2000u
/** Bit offset of HMH_8852_IOPCONF_A13_ENA_MASK.  */
#define HMH_8852_IOPCONF_A13_ENA_POS 13
/** InteropConfig_Ena: Enable bit for delayed link drop for a second train to avoid stuck
of CNTX/GSPN based ATU-R (ADSL2/2+ only).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A12_ENA_MASK 0x1000u
/** Bit offset of HMH_8852_IOPCONF_A12_ENA_MASK.  */
#define HMH_8852_IOPCONF_A12_ENA_POS 12
/** InteropConfig_Ena: Enable bit for Standard Compliant LPR Detection.
If enabled, a far-end LPR primitive occurs when 2 or more out of 3 consecutively
received LPR indicator bit values are set to 0. If disabled, a far-end LPR primitive
occurs when 1 (or more) received LPR indicator bits are set to 0.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A11_ENA_MASK 0x0800u
/** Bit offset of HMH_8852_IOPCONF_A11_ENA_MASK.  */
#define HMH_8852_IOPCONF_A11_ENA_POS 11
/** InteropConfig_Ena: Enable bit for LPR/RDI Indicator Bit Evaluation for Reinit (ADSL only).
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A10_ENA_MASK 0x0400u
/** Bit offset of HMH_8852_IOPCONF_A10_ENA_MASK. */
#define HMH_8852_IOPCONF_A10_ENA_POS 10
/** InteropConfig_Ena: Enable bit for Deactivation of Dummy Byte Insertion (ADSL only).
This bit enables the deactivation of dummy byte insertion. If deactivation is
enabled the extended downstream framing received by the CPE will be checked whether
Np and Dp are coprime and if not, the non-standard compliant framing will not be
accepted leading to an abort of the training. If deactivation is disabled (default)
the extended downstream framing received by the CPE will be checked whether Np and Dp
are coprime and if not, dummy byte insertion into the FEC frame will be applied
for making Np and Dp coprime.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A9_ENA_MASK 0x0200u
/** Bit offset of HMH_8852_IOPCONF_A9_ENA_MASK. */
#define HMH_8852_IOPCONF_A9_ENA_POS 9
/** InteropConfig_Ena: Enable bit for Deactivation of Upstream Bitswaps in All ADSL Modes (ADSL only).
   This bit deactivates upstream bitswaps in all modes if a GSPN based ATU-R has
   been detected in handshake.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A8_ENA_MASK 0x0100u
/** Bit offset of HMH_8852_IOPCONF_A8_ENA_MASK. */
#define HMH_8852_IOPCONF_A8_ENA_POS 8
/** InteropConfig_Ena: Enable bit for Deactivation of Upstream Bitswaps in ADSL2x BDCM (ADSL only).
This bit deactivates upstream bitswaps in ADSL2x if a BDCM based ATU-R has been
detected in handshake.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A7_ENA_MASK 0x0080u
/** Bit offset of HMH_8852_IOPCONF_A7_ENA_MASK. */
#define HMH_8852_IOPCONF_A7_ENA_POS 7
/** InteropConfig_Ena: Enable bit for Shorter C-QUIET1 (ADSL only).
   If enabled the length of C-QUIET state (see also 8.13.3.1.1/G.992.3) will be
   shortened from approx. 1500 symbols to approx. the half (depends also on ATU-R).
   A shorter C-QUIET1 state reduces the training time and a possible crosstalk
   influence on ATU-R.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A6_ENA_MASK 0x0040u
/** Bit offset of HMH_8852_IOPCONF_A6_ENA_MASK. */
#define HMH_8852_IOPCONF_A6_ENA_POS 6
/** InteropConfig_Ena: Enable bit for Deactivation of Upstream Bitswaps from/to 0/1-bit Loadings (ADSL only).
   This bit deactivates upstream bitswaps from/to 1-bit or from/to 0-bit loadings
   if a GSPN based ATU-R has been detected in handshake.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
 */
#define HMH_8852_IOPCONF_A5_ENA_MASK 0x0020u
/** Bit offset of HMH_8852_IOPCONF_A5_ENA_MASK. */
#define HMH_8852_IOPCONF_A5_ENA_POS 5
/** InteropConfig_Ena: Enable bit for Deactivation of Upstream Bitswaps in G.DMT (ADSL1 only).
   This bit deactivates upstream bitswaps in ADSL1 if a GSPN based ATU-R has been
   detected in handshake.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A4_ENA_MASK 0x0010u
/** Bit offset of HMH_8852_IOPCONF_A4_ENA_MASK. */
#define HMH_8852_IOPCONF_A4_ENA_POS 4
/** InteropConfig_Ena: Enable bit for Dynamic Power Adjustment (DPA) in ADSL.
   Enable bit for DPA, which does MAXSNRMus Showtime supervision with fine gains.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0

@note
The same feature in VDSL is controlled by @ref _MSG_CMD_ALGORITHM_CONTROL_SET_,
bit @ref HMH_8502_Power_PSD14_DPA_VDSL_ENA_MASK.
*/
#define HMH_8852_IOPCONF_A3_ENA_MASK 0x0008u
/** Bit offset of HMH_8852_IOPCONF_A3_ENA_MASK. */
#define HMH_8852_IOPCONF_A3_ENA_POS 3
/** InteropConfig_Ena: Enable bit for Permission of Reduced TARSNRM (ADSL only).
Enables the permission of 2 dB reduced target margin TARSNRM during ADSL trainings
with fixed data rate configurations (Max_Rate = Min_Rate). If the feature is not
enabled, training will be aborted if TARSNRM can't be reached.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A2_ENA_MASK 0x0004u
/** Bit offset of HMH_8852_IOPCONF_A2_ENA_MASK. */
#define HMH_8852_IOPCONF_A2_ENA_POS 2
/** InteropConfig_Ena: Enable bit for Downstream Power-Cutback Correction in ADSL1 (ADSL1 only).
This bit activates downstream PCB correction in ADSL1 on short loops if a GSPN
based ATU-R has been detected in handshake.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A1_ENA_MASK 0x0002u
/** Bit offset of HMH_8852_IOPCONF_A1_ENA_MASK. */
#define HMH_8852_IOPCONF_A1_ENA_POS 1
/** InteropConfig_Ena: Enable bit for INP Protection Improvement (VDSL only).
Enables a more restrictive framing parameter calculation algorithm which leads
to a more conservative INP protection for the configured MININP.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A0_ENA_MASK 0x0001u
/** Bit offset of HMH_8852_IOPCONF_A0_ENA_MASK. */
#define HMH_8852_IOPCONF_A0_ENA_POS 0

/*===================   UP  DIS start ===========================================================*/

/** InteropConfig_Dis15: Reserved. */
#define HMH_8852_IOPCONF_A15_DIS_MASK 0x8000u
/** Bit offset of HMH_8852_IOPCONF_A15_DIS_MASK.  */
#define HMH_8852_IOPCONF_A15_DIS_POS 15

/** InteropConfig_Dis14: Disable bit for suppressing DS-Bitswap Rejects for BDCM based xTU-R.
See description of @ref HMH_8852_IOPCONF_A14_ENA_MASK.
\li 1: Disable
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A14_DIS_MASK 0x4000u
/** Bit offset of HMH_8852_IOPCONF_A14_DIS_MASK.  */
#define HMH_8852_IOPCONF_A14_DIS_POS 14
/** InteropConfig_Dis: Disable bit for extended RFI band edges for BDCM based CPEs (VDSL only).
See description of @ref HMH_8852_IOPCONF_A13_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A13_DIS_MASK 0x2000u
/** Bit offset of HMH_8852_IOPCONF_A13_DIS_MASK.  */
#define HMH_8852_IOPCONF_A13_DIS_POS 13
/** InteropConfig_Dis: Disable bit for delayed link drop for a second train (ADSL2/2+ only).
See description of @ref HMH_8852_IOPCONF_A12_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A12_DIS_MASK 0x1000u
/** Bit offset of HMH_8852_IOPCONF_A12_DIS_MASK.  */
#define HMH_8852_IOPCONF_A12_DIS_POS 12
/** InteropConfig_Dis: Disable bit for Standard Compliant LPR Detection(ADSL2/2+ only).
See description of @ref HMH_8852_IOPCONF_A11_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A11_DIS_MASK 0x0800u
/** Bit offset of HMH_8852_IOPCONF_A11_DIS_MASK.  */
#define HMH_8852_IOPCONF_A11_DIS_POS 11
/** InteropConfig_Dis: Disable bit for LPR/RDI Indicator Bit Evaluation for Reinit (ADSL only)
See description of @ref HMH_8852_IOPCONF_A10_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A10_DIS_MASK 0x0400u
/** Bit offset of HMH_8852_IOPCONF_A10_DIS_MASK.  */
#define HMH_8852_IOPCONF_A10_DIS_POS 10
/** InteropConfig_Dis: Disable bit for Deactivation of Dummy Byte Insertion (ADSL only).
See description of @ref HMH_8852_IOPCONF_A9_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A9_DIS_MASK 0x0200u
/** Bit offset of HMH_8852_IOPCONF_A9_DIS_MASK. */
#define HMH_8852_IOPCONF_A9_DIS_POS 9
/** InteropConfig_Dis: Disable bit for Deactivation of Upstream Bitswaps in All ADSL Modes (ADSL only).
See description of @ref HMH_8852_IOPCONF_A8_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A8_DIS_MASK 0x0100u
/** Bit offset of HMH_8852_IOPCONF_A8_DIS_MASK. */
#define HMH_8852_IOPCONF_A8_DIS_POS 8
/** InteropConfig_Dis: Disable bit for Deactivation of Upstream Bitswaps in ADSL2x BDCM (ADSL only).
See description of @ref HMH_8852_IOPCONF_A7_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A7_DIS_MASK 0x0080u
/** Bit offset of HMH_8852_IOPCONF_A7_DIS_MASK. */
#define HMH_8852_IOPCONF_A7_DIS_POS 7
/** InteropConfig_Dis: Disable bit for Shorter C-QUIET1 (ADSL only).
See description of @ref HMH_8852_IOPCONF_A6_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A6_DIS_MASK 0x0040u
/** Bit offset of HMH_8852_IOPCONF_A6_DIS_MASK. */
#define HMH_8852_IOPCONF_A6_DIS_POS 6
/** InteropConfig_Dis: Disable bit for Deactivation of Upstream Bitswaps from/to 0/1-bit Loadings (ADSL only).
See description of @ref HMH_8852_IOPCONF_A5_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A5_DIS_MASK 0x0020u
/** Bit offset of HMH_8852_IOPCONF_A5_DIS_MASK. */
#define HMH_8852_IOPCONF_A5_DIS_POS 5
/** InteropConfig_Dis: Disable bit for Deactivation of Upstream Bitswaps in G.DMT (ADSL1 only).
See description of @ref HMH_8852_IOPCONF_A4_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8852_IOPCONF_A4_DIS_MASK 0x0010u
/** Bit offset of HMH_8852_IOPCONF_A4_DIS_MASK. */
#define HMH_8852_IOPCONF_A4_DIS_POS 4
/** InteropConfig_Dis: Disable bit for DPA in ADSL.
See description of @ref HMH_8852_IOPCONF_A3_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A3_DIS_MASK 0x0008u
/** Bit offset of HMH_8852_IOPCONF_A3_DIS_MASK. */
#define HMH_8852_IOPCONF_A3_DIS_POS 3
/** InteropConfig_Dis: Disable bit for Permission of Reduced TARSNRM (ADSL only).
See description of @ref HMH_8852_IOPCONF_A2_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A2_DIS_MASK 0x0004u
/** Bit offset of HMH_8852_IOPCONF_A2_DIS_MASK. */
#define HMH_8852_IOPCONF_A2_DIS_POS 2
/** InteropConfig_Dis: Disable bit for Downstream Power-Cutback Correction in ADSL1 (ADSL1 only).
See description of @ref HMH_8852_IOPCONF_A1_ENA_MASK.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A1_DIS_MASK 0x0002u
/** Bit offset of HMH_8852_IOPCONF_A1_DIS_MASK. */
#define HMH_8852_IOPCONF_A1_DIS_POS 1
/** InteropConfig_Dis: Disable bit for INP Protection Improvement (VDSL only).
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8852_IOPCONF_A0_DIS_MASK 0x0001u
/** Bit offset of HMH_8852_IOPCONF_A0_DIS_MASK. */
#define HMH_8852_IOPCONF_A0_DIS_POS 0
/*===================   UP  DIS end ===========================================================*/


/** Configures interoperability settings.

   @note
   See note in @ref _MSG_CMD_OPERATION_OPTIONS_SET_ about the usage of the Enable/Disable bits.
*/
typedef struct
{
   /** InteropConfig_Ena. */
   T_HMH_ParaU16 InteropConfig_Ena;
   /** InteropConfig_Dis. */
   T_HMH_ParaU16 InteropConfig_Dis;
} T_HMH_CmdInteropConfigSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_INTEROP_CONFIG_SET_ ACK_Interop_Config_Set
 *  @{
 */
/** Message ID for ACK_Interop_Config_Set. */
#define HMH_ACK_INTEROP_CONFIG_SET 0x8852u
/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_CPE_OPTIONS_SELECT_ CMD_CPE_Options_Select
 *  @{
 */

/** Message ID for CMD_CPE_Options_Select. */
#define HMH_CMD_CPE_OPTIONS_SELECT 0x8854u

/** Message properties for CMD_CPE_Options_Select. */
#define HMH_CMD_CPE_OPTIONS_SELECT_EXTEND (HMH_CMD_CPE_OPTIONS_SELECT | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)


/*===================   CPE Options ENA start ===========================================================*/
/** CpeOpts_Ena: Enable-Bit for Option 15.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
 */
#define HMH_8854_CPEOPT_EO15_ENA_MASK 0x8000u
/** Bit offset of HMH_8854_CPEOPT_EO15_ENA_MASK.  */
#define HMH_8854_CPEOPT_EO15_ENA_POS 15
/** CpeOpts_Ena: Enable-Bit for Option 13.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
 */
#define HMH_8854_CPEOPT_EO13_ENA_MASK 0x2000u
/** Bit offset of HMH_8854_CPEOPT_EO13_ENA_MASK.  */
#define HMH_8854_CPEOPT_EO13_ENA_POS 13
/** CpeOpts_Ena: Enable-Bit for Option 2.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8854_CPEOPT_EO2_ENA_MASK 0x0004u
/** Bit offset of HMH_8854_CPEOPT_EO2_ENA_MASK. */
#define HMH_8854_CPEOPT_EO2_ENA_POS 2
/** CpeOpts_Ena: Enable-Bit for Option 1.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8854_CPEOPT_EO1_ENA_MASK 0x0002u
/** Bit offset of HMH_8854_CPEOPT_EO1_ENA_MASK. */
#define HMH_8854_CPEOPT_EO1_ENA_POS 1
/** CpeOpt_Ena: Enable-Bit for Option 0.
\li 1: Enabled
\li 0: No Effect
\li Default Value: 0
*/
#define HMH_8854_CPEOPT_EO0_ENA_MASK 0x0001u
/** Bit offset of HMH_8854_CPEOPT_EO0_ENA_MASK. */
#define HMH_8854_CPEOPT_EO0_ENA_POS 0

/*===================   CPE Options DIS start ===========================================================*/
/** CpeOpt_Dis: Disable-Bit for Option 15.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
 */
#define HMH_8854_CPEOPT_EO15_DIS_MASK 0x8000u
/** Bit offset of HMH_8854_CPEOPT_EO15_DIS_MASK.  */
#define HMH_8854_CPEOPT_EO15_DIS_POS 15
/** CpeOpts_Dis: Disable-Bit for Option 13.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
 */
#define HMH_8854_CPEOPT_EO13_DIS_MASK 0x2000u
/** Bit offset of HMH_8854_CPEOPT_EO13_DIS_MASK.  */
#define HMH_8854_CPEOPT_EO13_DIS_POS 13
/** CpeOpts_Dis: Disable-Bit for Option 2.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8854_CPEOPT_EO2_DIS_MASK 0x0004u
/** Bit offset of HMH_8854_CPEOPT_EO2_DIS_MASK. */
#define HMH_8854_CPEOPT_EO2_DIS_POS 2
/** CpeOpts_Dis: Disable-Bit for Option 1.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8854_CPEOPT_EO1_DIS_MASK 0x0002u
/** Bit offset of HMH_8854_CPEOPT_EO1_DIS_MASK. */
#define HMH_8854_CPEOPT_EO1_DIS_POS 1
/** CpeOpts_Dis: Disable-Bit for Option 0.
\li 1: Disabled
\li 0: No Effect
\li Default Value: 1
*/
#define HMH_8854_CPEOPT_EO0_DIS_MASK 0x0001u
/** Bit offset of HMH_8854_CPEOPT_EO0_DIS_MASK. */
#define HMH_8854_CPEOPT_EO0_DIS_POS 0



/** Configures optional CPE specific features.
    Following list contains the meaning of CPE options.
    - Option 0: Support of enhanced upstream framing with additional interleaver depth value D = 16
    - Option 1: Support of enhanced upstream framing with additional interleaver depth values D = 16, 32
    - Option 2: Support of enhanced upstream framing with additional interleaver depth values D = 16, 32, 64
    - Option 13: Support for disabling Annex M in case of consecutives timeouts
    - Option 15: Support of 13-bit upstream bit loading limitation in Annex M operation mode

    Following list contains the meaning of Vendor letter.
    - Vendor a: LQ (AMAZON, DANUBE, VINAX)
    - Vendor b: Former-TI (AR7, UR8)
    - Vendor c: Broadcom
    - Vendor d: Globespan

    The bit @ref _MSG_CMD_ALGORITHM_CONTROL_SET_ [HMH_8502_Framing1_ENA_MASK]
    overrules the bits EO2a, EO1a, EO0a if the LQ CPE FW supports the end-to-end
    feature, i.e. then all integer values up to 64 can be used for the upstream
    interleaver depth.

   @note
   See note in @ref _MSG_CMD_OPERATION_OPTIONS_SET_ about the usage of the Enable/Disable bits.
*/
typedef struct
{
   /** CPE Options for Vendor a, Enable Bits.
    Bitmap (CpeOpts_Ena), description starting at HMH_8854_CPEOPT_EO15_ENA_MASK.
   */
   T_HMH_ParaU16 CpeOpts_A_Ena;
   /** CPE Options for Vendor a, Disable Bits.
    Bitmap (CpeOpts_Dis), description starting at HMH_8854_CPEOPT_EO15_DIS_MASK.
   */
   T_HMH_ParaU16 CpeOpts_A_Dis;
   /** CPE Options for Vendor b, Enable Bits.
    Bitmap (CpeOpts_Ena), description starting at HMH_8854_CPEOPT_EO15_ENA_MASK.
   */
   T_HMH_ParaU16 CpeOpts_B_Ena;
   /** CPE Options for Vendor b, Disable Bits.
    Bitmap (CpeOpts_Dis), description starting at HMH_8854_CPEOPT_EO15_DIS_MASK.
   */
   T_HMH_ParaU16 CpeOpts_B_Dis;
   /** CPE Options for Vendor c, Enable Bits.
    Bitmap (CpeOpts_Ena), description starting at HMH_8854_CPEOPT_EO15_ENA_MASK.
   */
   T_HMH_ParaU16 CpeOpts_C_Ena;
   /** CPE Options for Vendor c, Disable Bits.
    Bitmap (CpeOpts_Dis), description starting at HMH_8854_CPEOPT_EO15_DIS_MASK.
   */
   T_HMH_ParaU16 CpeOpts_C_Dis;
   /** CPE Options for Vendor d, Enable Bits.
    Bitmap (CpeOpts_Ena), description starting at HMH_8854_CPEOPT_EO15_ENA_MASK.
   */
   T_HMH_ParaU16 CpeOpts_D_Ena;
   /** CPE Options for Vendor d, Disable Bits.
    Bitmap (CpeOpts_Dis), description starting at HMH_8854_CPEOPT_EO15_DIS_MASK.
   */
   T_HMH_ParaU16 CpeOpts_D_Dis;
} T_HMH_CmdCpeOptionsSelect;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_CPE_OPTIONS_SELECT_ ACK_CPE_Options_Select
 *  @{
 */
/** Message ID for ACK_CPE_Options_Select. */
#define HMH_ACK_CPE_OPTIONS_SELECT 0x8854u
/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_TIMESYNC_O_CONFIGURE_ CMD_Timesync_O_Configure
 *  @{
 */

/** Message ID for CMD_Timesync_O_Configure. */
#define HMH_CMD_TIMESYNC_O_CONFIGURE 0x8F09u

/** Message properties for CMD_Timesync_O_Configure. */
#define HMH_CMD_TIMESYNC_O_CONFIGURE_EXTEND (HMH_CMD_TIMESYNC_O_CONFIGURE | PROP_FAST | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** TimeSync: NTR-Synchronization.
    Indicates, whether the PMD sample clock is locked to the NTR or not (see clause 12.3.4.2.3 of G.9701)
    - 1B: PMD sample clock is locked to the NTR
    - 0B: PMD sample clock is independent from the NTR
    - Default Value: 0B
*/
#define HMH_8F09_NTR_SYNC_MASK 0x0004u
/** Bit offset of HMH_8F09_NTR_SYNC_MASK. */
#define HMH_8F09_NTR_SYNC_POS 2


/** TimeSync: Time-of-Day Synchronization (ToD).
    - 00B: Disabled
    - 01B: ToD frequency synchronization with the PMD sample clock being frequency
           locked to the ToD network clock is used for time synchronization.
    - 10B: ToD frequency synchronization via the processing of ToD phase difference
           values is used for time synchronization.
    - Default Value: 00B
*/
#define HMH_8F09_TOD_SYNC_MASK 0x0003u
/** Bit offset of HMH_8F09_TOD_SYNC_MASK. */
#define HMH_8F09_TOD_SYNC_POS 0

/** The message configures time synchronization related parameters at the CO. */
typedef struct
{
   /** Time Synchronization.
    Bitmap, description starting at HMH_8F09_TOD_SYNC_MASK.
   */
   T_HMH_ParaU16 TimeSync;
} T_HMH_CmdTimesyncOConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_TIMESYNC_O_CONFIGURE_ ACK_Timesync_O_Configure
 *  @{
 */
/** Message ID for ACK_Timesync_O_Configure. */
#define HMH_ACK_TIMESYNC_O_CONFIGURE 0x8F09u
/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_TIMESYNC_R_CONFIGURE_ CMD_Timesync_R_Configure
 *  @{
 */

/** Message ID for CMD_Timesync_R_Configure. */
#define HMH_CMD_TIMESYNC_R_CONFIGURE 0x8F0Au

/** Message properties for CMD_Timesync_R_Configure. */
#define HMH_CMD_TIMESYNC_R_CONFIGURE_EXTEND (HMH_CMD_TIMESYNC_R_CONFIGURE | PROP_FAST | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** TimeSync: Time-of-Day Synchronization (ToD).
    - @ref VNX_ENABLE; ToD is required.
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8F0A_TOD_SYNC_MASK 0x0003u
/** Bit offset of HMH_8F0A_TOD_SYNC_MASK. */
#define HMH_8F0A_TOD_SYNC_POS 0

/** The message configures time synchronization related parameters at the CPE. */
typedef struct
{
    /** Time Synchronization.
    Bitmap, description starting at HMH_8F0A_TOD_SYNC_MASK.
    */
    T_HMH_ParaU16 TimeSync;
    /** Time Synchronization Period (TSP).
    The maximum increment in number of superframes of the t1 instant number
    contained in two consecutive transmissions of the "time synchronization"
    eoc command.
    - Format: TSP/16
    - Range: 160 to 4080 superframes
    - Min. Value: 10D
    - Max. Value: 255D
    - Default Value: 255D
    */
   T_HMH_ParaU16 Tsp;
} T_HMH_CmdTimesyncRConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_TIMESYNC_R_CONFIGURE_ ACK_Timesync_R_Configure
 *  @{
 */
/** Message ID for ACK_Timesync_R_Configure. */
#define HMH_ACK_TIMESYNC_R_CONFIGURE 0x8F0Au
/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_TEMP_CHECK_CONFIGURE_ CMD_Temp_Check_Configure
 *  @{
 */

/** Message ID for CMD_Temp_Check_Configure.  */
#define HMH_CMD_TEMP_CHECK_CONFIGURE 0x8837u

/** Message properties for CMD_Temp_Check_Configure.  */
#define HMH_CMD_TEMP_CHECK_CONFIGURE_EXTEND (HMH_CMD_TEMP_CHECK_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)


/** The message configures parameters for the chipset overtemperature protection
    mechanism.
    
    If enabled and the temperature sensors on the chip reach or exceed
    the configured overtemperature threshold, the FW will enter FAIL state 
    indicating the dedicated @ref S_TEMP suberror code in conjunction with system 
    error code @ref E_CHIPSET. 
*/
typedef struct
{
   /** Overtemperature Protection On/Off.
    Enable/Disable the chip overtemperature protection.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_ENABLE
   */
   T_HMH_ParaU16 TempCheckEnable;
   /** Overtemperature Threshold.
   Temperature at which the overtemperature protection mechanismus is activated.
   - Format: in units of 0.5 degree Celsius
   - Default Value: 0xFA

   @note
   0xFA= 250 corresponds to 125 degrees celsius.
   */
   T_HMH_ParaU16 OvertempThresh;
} T_HMH_CmdTempCheckConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_TEMP_CHECK_CONFIGURE_ ACK_Temp_Check_Configure
 *  @{
 */

/** Message ID for ACK_Temp_Check_Configure.  */
#define HMH_ACK_TEMP_CHECK_CONFIGURE 0x8837u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_AUTOMODE_CONFIGURE_ CMD_Automode_Configure
 *  @{
 */

/** Message ID for CMD_Automode_Configure. */
#define HMH_CMD_AUTOMODE_CONFIGURE 0x8856u

/** Message properties for CMD_Automode_Configure. */
#define HMH_CMD_AUTOMODE_CONFIGURE_EXTEND (HMH_CMD_AUTOMODE_CONFIGURE | PROP_ADSL | PROP_V3_X | PROP_IDLE)

/** Automode1_4: Reserved. */
#define HMH_8856_AUTOMODE4_MASK 0x0010u
/** Bit offset of HMH_8856_AUTOMODE4_MASK. */
#define HMH_8856_AUTOMODE4_POS 4
/** Automode1: Optimization.
    2-Bit optimization criteria.
    - 1: Upstream only optimization
    - 2: Downstream only optimization
    - 3: Upstream+Downstream optimization
*/
#define HMH_8856_AUTOMODE_OPTIMIZE_MASK 0x000Cu
/** Bit offset of HMH_8856_AUTOMODE_OPTIMIZE_MASK. */
#define HMH_8856_AUTOMODE_OPTIMIZE_POS 2
/** Automode1: Force Annex L after probe training error.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8856_AUTOMODE_FORCE_ANXL_MASK 0x0002u
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** Bit offset of HMH_8856_AUTOMODE_FORCE_ANXL_MASK. */
#define HMH_8856_AUTOMODE_FORCE_ANXL_POS 1

/** Automode1: Automode Enable
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
@note
If automode is enabled, a probe training is always done.
*/
#define HMH_8856_AUTOMODE_ENA_MASK 0x0001u
/** Bit offset of HMH_8856_AUTOMODE_ENA_MASK. */
#define HMH_8856_AUTOMODE_ENA_POS 0

/** Configures the ADSL automode.
The ADSL automode includes the modes ADSL2+ Anx A, ADSL2 Anx A and ADSL2 AnxL Mask1.
A probe training is done in the highest ATU-R/C common mode.  Optimization criteria
is the rate: upstream + downstream.
The involved flavours must be assigned the highest ADSL priorities in the above
listed sequence with @ref _MSG_CMD_MULTIMODE_PRIO_SET_, otherwise a mode select
would be done into a higher-priority ADSL flavour (if supported by CPE too) not
belonging to the automode.

@note
It is possible to assign the highest priority to VDSL, the next lower ones to the
ADSL automode flavours and still lower ones to the ADSL non-automode flavours. In this
case the ADSL automode becomes effective if there is no common VDSL mode.
*/
typedef struct
{
   /** Automode1.
       Bit mask, description starting at @ref HMH_8856_AUTOMODE4_MASK. */
   T_HMH_ParaU16 Automode1;
} T_HMH_CmdAutomodeConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AUTOMODE_CONFIGURE_ ACK_Automode_Configure
 *  @{
*/
/** Message ID for ACK_Automode_Configure.  */
#define HMH_ACK_AUTOMODE_CONFIGURE 0x8856u
/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DIGITAL_FILTER_SET_ CMD_Digital_Filter_Set
 *  @{
 */

/** Message ID for CMD_Digital_Filter_Set. */
#define HMH_CMD_DIGITAL_FILTER_SET 0x8504u

/** Message properties for CMD_Digital_Filter_Set.  */
#define HMH_CMD_DIGITAL_FILTER_SET_EXTEND (HMH_CMD_DIGITAL_FILTER_SET | PROP_VDSL | PROP_ADSL |PROP_V3_X | PROP_IDLE)

/**  VDSL over POTS (Default).
    (Also VDSL over POTS for scenarios with additional PSD mask limitations in
    the POTS band) */
#define HMH_8504_FILTER_POTS 0
/**  VDSL over ISDN.
     High-pass cut-off frequency at 138KHz. */
#define HMH_8504_FILTER_ISDN 1
/**  No filter.
     (Only DC-blocking) for all-digital loop scenarios.
*/
#define HMH_8504_FILTER_OFF 2
/** The message controls the digital high-pass filters.
    For normal operation (Showtime) it is effective for VDSL2 only, whereas for
    all ADSL modes the high-pass filter is selected automatically based on the
    activated Annex. In DMTscope (transition to "TEST" state) the message is
    effective for both, VDSL and ADSL.
*/
typedef struct
{
   /** Filter Operation Mode.
   The following operation modes can be selected:
   - @ref HMH_8504_FILTER_POTS
   - @ref HMH_8504_FILTER_ISDN
   - @ref HMH_8504_FILTER_OFF
   - Default Value: @ref HMH_8504_FILTER_POTS
   */
   T_HMH_ParaU16 OpMode;
} T_HMH_CmdDigitalFilterSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DIGITAL_FILTER_SET_ ACK_Digital_Filter_Set
 *  @{
 */

/** Message ID for ACK_Digital_Filter_Set.  */
#define HMH_ACK_DIGITAL_FILTER_SET 0x8504u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DIGITAL_FILTER_GET_ CMD_Digital_Filter_Get
 *  @{
 */

/** Message ID for CMD_Digital_Filter_Get.  */
#define HMH_CMD_DIGITAL_FILTER_GET 0x0504u

/** Message properties for CMD_Digital_Filter_Get.  */
#define HMH_CMD_DIGITAL_FILTER_GET_EXTEND (HMH_CMD_DIGITAL_FILTER_GET | PROP_VDSL | PROP_V3_X | PROP_ALL)

typedef struct
{
   /** Number of Bytes to be read.
   - Fixed Value: 2D
   */
   T_HMH_ParaU16 NumRead;
} T_HMH_CmdDigitalFilterGet;


/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DIGITAL_FILTER_GET_ ACK_Digital_Filter_Get
 *  @{
 */

/** Message ID for ACK_Digital_Filter_Get.  */
#define HMH_ACK_DIGITAL_FILTER_GET 0x0504u

/** Reads back the configured settings of the digital high-pass filters as
    written by CMD_Digital_Filter_Set. */
typedef struct
{
   /** Filter Operation Mode.
   Format and values: as @ref _MSG_CMD_DIGITAL_FILTER_SET_
   */
   T_HMH_ParaU16 OpMode;
} T_HMH_AckDigitalFilterGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_HYBRID_SELECT_ CMD_Hybrid_Select
 *  @{
 */

/** Message ID for CMD_Hybrid_Select.  */
#define HMH_CMD_HYBRID_SELECT 0x8505u

/** Message properties for CMD_Hybrid_Select.  */
#define HMH_CMD_HYBRID_SELECT_EXTEND (HMH_CMD_HYBRID_SELECT | PROP_VDSL | PROP_ADSL | PROP_V3_X | PROP_IDLE)

/** Selection of the used hybrid. Based on this selection the FW performs hybrid-related adjustments.*/
typedef struct
{
   /** Hybrid Type Selection.
       Selection of the used hybrid. Based on this selection the FW takes e.g. care
       of any major gain corrections. \n
       CO Hybrid types for Geminax replacements:
       - @ref HYB_CO_GMX_POTS_ST
       - @ref HYB_CO_GMX_ISDN_ST \n
       CO Hybrid types for VINAX replacements:
       - @ref HYB_CO_AD_25_30_20V_ITU_SF5
       - @ref HYB_CO_AD_25_30_20V_ITU_SF5_V2 (Default)
       - @ref HYB_CO_Class_H_POTS_12V
       - @ref HYB_CO_Class_H_POTS_12V_V2
   */
   T_HMH_ParaU16 HybridType;
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
} T_HMH_CmdHybridSelect;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_HYBRID_SELECT_ ACK_Hybrid_Select
 *  @{
 */

/** Message ID for ACK_Hybrid_Select.  */
#define HMH_ACK_HYBRID_SELECT 0x8505u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_GAIN_CALIBRATION_SET_ CMD_Gain_Calibration_Set
 *  @{
 */

/** Message ID for CMD_Gain_Calibration_Set.  */
#define HMH_CMD_GAIN_CALIBRATION_SET 0x8833u

/** Message properties for CMD_Gain_Calibration_Set.  */
#define HMH_CMD_GAIN_CALIBRATION_SET_EXTEND (HMH_CMD_GAIN_CALIBRATION_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Sets transmit and receive gain value for the gain calibration. */
typedef struct
{
  /** DSL Mode Selector.
    Selector field specifying for which DSL flavour
    the subsequent parameter set of the message is
    valid.
   */
   T_HMH_CmdGainCalibrationSetSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** Configuration values. */
   T_HMH_CmdGainCalibrationSetSingle tGainVals;
} T_HMH_CmdGainCalibrationSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_GAIN_CALIBRATION_SET_ ACK_Gain_Calibration_Set
 *  @{
 */

/** Message ID for ACK_Gain_Calibration_Set.  */
#define HMH_ACK_GAIN_CALIBRATION_SET 0x8833u

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_LINE_DRIVER_SELECT_  CMD_Line_Driver_Select
 *  @{
 */

/** Message ID for CMD_Line_Driver_Select.  */
#define HMH_CMD_LINE_DRIVER_SELECT 0x8506u

/** Message properties for CMD_Line_Driver_Select.  */
#define HMH_CMD_LINE_DRIVER_SELECT_EXTEND (HMH_CMD_LINE_DRIVER_SELECT | PROP_VDSL | PROP_ADSL |PROP_V3_X | PROP_IDLE)


/** DriverOptions: LD Control Swap.
   The parameter is valid only in case of DriverType= @ref LD_VNX_THS6226_CLASS_H.
   If enabled, the serial control information for line-driver channels A/B are
   swapped.

   - @ref VNX_ENABLE; (Swapping is ON.)
   - @ref VNX_DISABLE; (Swapping is OFF. Mapping of line-driver channels A/B
     according to reference schematics.)
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8506_THS6226_CTRLSWAP_MASK 0x0001u
/** DriverOptions: Bit offset of HMH_8506_THS6226_CTRLSWAP_MASK.  */
#define HMH_8506_THS6226_CTRLSWAP_POS 0


/** Basic line-driver selections.
Based on this selection the FW performs line-driver related configurations like
chosing the appropriate line-driver control interface, enabling peak prediction etc.
*/
typedef struct
{
   /** Line Driver Selection.
   Types for Geminax replacements:
   - @ref LD_GMX_PEF55602_V2_1 (Not supported until further notice)
   - @ref LD_GMX_PEF66602_V3_1
   - @ref LD_GMX_ADLD8405_CLASS_H
   - @ref LD_GMX_ADLD8403_CLASS_H

   Types for Vinax replacements:
   - @ref LD_VNX_PEF88602_V3_1
   - @ref LD_VNX_THS6226_CLASS_H
   - @ref LD_VNX_THS6226A_CLASS_H
   */
   T_HMH_ParaU16 DriverType;
   /** Line Driver Control.
   Switches the line driver permanently on/off, independent of the status of
   the belonging links.

   - @ref VNX_ENABLE; Line driver ON.
   - @ref VNX_DISABLE; Line driver OFF.
   - Default Value: @ref VNX_DISABLE

   */
   T_HMH_ParaU16 Control;
   /** Line Driver Options.
       Bitmap starting at @ref HMH_8506_THS6226_CTRLSWAP_MASK */
   T_HMH_ParaU16 DriverOptions;
} T_HMH_CmdLineDriverSelect;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_LINE_DRIVER_SELECT_  ACK_Line_Driver_Select
 *  @{
 */

/** Message ID for ACK_Line_Driver_Select.  */
#define HMH_ACK_LINE_DRIVER_SELECT 0x8506u


/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_LINE_DRIVER_THRESH_SET_ CMD_Line_Driver_Thresh_Set
 *  @{
 */

/** Message ID for CMD_Line_Driver_Thresh_Set.  */
#define HMH_CMD_LINE_DRIVER_THRESH_SET 0x8836u

/** Message properties for CMD_Line_Driver_Thresh_Set.  */
#define HMH_CMD_LINE_DRIVER_THRESH_SET_EXTEND (HMH_CMD_LINE_DRIVER_THRESH_SET | PROP_VDSL | PROP_ADSL |PROP_V3_X | PROP_IDLE)

/** PpsThresh: PPS Threshold.
    The transmit level threshold for firing the peak-prediction signal for
    Class-H line-drivers. Only applicable for line-drivers which require a
    dedicated peak-prediction signal from the VINAX chipset like THS6226.
    Format: 17Bit unsigned integer.
    - Min. Value: 0x00000000
    - Max. Value: 0x0001FFFF
    - Default Value: TBD (for THS6226 with 12V supply)
*/
#define HMH_8836_PPS_THRESH_MASK 0x0001FFFFu
/** PpsThresh: Bit offset of HMH_8836_PPS_THRESH_MASK.  */
#define HMH_8836_PPS_THRESH_POS 0

/** Used to configure several line driver threshold parameters like e.g. the Peak
to Average Ratio Reduction (PARR).
*/
typedef struct
{
   /** PARR Tx Power Threshold (ADSL only).
    VINAX-V3: ADSL2+ Annex A only; GEMINAX-V3: ADSL1/2/2+;
    The transmit power threshold at which the PARR algorithm is enabled. The
    PARR algorithm is activated if the transmit power level exceeds this threshold.
    This parameter is valid as soon as a Class-AB line-driver is selected with
    message @ref _MSG_CMD_LINE_DRIVER_SELECT_ and the PARR has been enabled
    through @ref _MSG_CMD_OPERATION_OPTIONS_SET_ (bit @ref HMH_8851_OOPT8_ENA_MASK).
    For Class-H line-drivers, this parameter has no effect.
    - Format: Q8.8 (for non-negativ values).
    - Default Value: 12D5H; corresponds to +18.83 dBm

    @note
    -# To configure e.g. 20.5 dBm, the value of 1480H has to be written.
    -# PARR can be disabled with the bit in @ref _MSG_CMD_OPERATION_OPTIONS_SET_ or by setting the
       threshold to a high value (like 25 dBm).
    */
    T_HMH_ParaU16 ParrTxThresh;
    /**  Charge-Pump Threshold.
    The transmit power threshold for enabling the charge-pump of Class-H line
    drivers. The parameter defines a power level. If the transmit PSD exceeds
    this power level, the charge-pump in the line-driver and the related prediction
    circuity is enabled. This parameter is not valid for Class-AB line-drivers.
    - Format: Q8.8 (positive numbers only).
    - Default Value: TBD.

    @note
    Effective for ADSL and all VDSL Profiles, not just 8b.
    */
    T_HMH_ParaU16 CpPowerThresh;
    /** PpsThresh. See @ref HMH_8836_PPS_THRESH_MASK */
    T_HMH_ParaU32 PpsThresh;
} T_HMH_CmdLineDriverThreshSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_LINE_DRIVER_THRESH_SET_ ACK_Line_Driver_Thresh_Set
 *  @{
 */

/** Message ID for ACK_Line_Driver_Thresh_Set.  */
#define HMH_ACK_LINE_DRIVER_THRESH_SET 0x8836u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #if 0   */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DBG_DEBUG_STREAM_CONTROL_ CMD_DBG_Debug_Stream_Control
 *  @{
 */

/** Message ID for CMD_DBG_Debug_Stream_Control.  */
#define HMH_CMD_DBG_DEBUG_STREAM_CONTROL 0xB3BAu

/** Message properties for CMD_DBG_Debug_Stream_Control.  */
#define HMH_CMD_DBG_DEBUG_STREAM_CONTROL_EXTEND (HMH_CMD_DBG_DEBUG_STREAM_CONTROL | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Parameter0: Enable/Disable Output of Debug-Stream.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_B3BA_CONTROL_MASK 0x0001u
/** Bit offset of HMH_B3BA_CONTROL_MASK.  */
#define HMH_B3BA_CONTROL_POS 0
/** Enables/Disables the output of so-called "debug streams" with additional
   debug information (see also EVT_DBG_Debug_Stream). */
typedef struct
{
   /** Parameter0.  */
   T_HMH_ParaU16 Parameter0;
} T_HMH_CmdDbgDebugStreamControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DBG_DEBUG_STREAM_CONTROL_ ACK_DBG_Debug_Stream_Control
 *  @{
 */

/** Message ID for ACK_DBG_Debug_Stream_Control.  */
#define HMH_ACK_DBG_DEBUG_STREAM_CONTROL 0xB3BAu

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DBG_DEBUG_STREAM_CONFIGURE_ CMD_DBG_Debug_Stream_Configure
 *  @{
 */

/** Message ID for CMD_DBG_Debug_Stream_Configure.  */
#define HMH_CMD_DBG_DEBUG_STREAM_CONFIGURE 0xB3BBu

/** Message properties for CMD_DBG_Debug_Stream_Configure.  */
#define HMH_CMD_DBG_DEBUG_STREAM_CONFIGURE_EXTEND (HMH_CMD_DBG_DEBUG_STREAM_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Writes a bit mask to configure which messages are output in the debug
    stream.The mask parameters constitute a 160-bit mask for enabling different
    sub-streams that will contribute to the over-all debug-stream. All masks have
    to be sent at once.

    @remark
    A pre-defined set of masks shall be used only. The bit position in the bitmask
    corresponds to the subtype number of the debug-(sub)stream as listed starting
    at @ref DSH_FSM_STATE.

*/
typedef struct
{
    /** Mask.
        Defaults:
        - Mask[0]: 0x00000000
        - Mask[1]: 0x00000192
        - Mask[2]: 0x0000007F
        - Mask[3]: 0x0000007F
        - Mask[4]: 0x00000000

        Mask[4] (SOC )Useful in VDSL and G. FAST only, not evaluated in ADSL modes ("Don't care")
    */
    T_HMH_ParaU32 Mask[5];
} T_HMH_CmdDbgDebugStreamConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DBG_DEBUG_STREAM_CONFIGURE_ ACK_DBG_Debug_Stream_Configure
 *  @{
 */

/** Message ID for ACK_DBG_Debug_Stream_Configure.  */
#define HMH_ACK_DBG_DEBUG_STREAM_CONFIGURE 0xB3BBu

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_EVT_DBG_DEBUG_STREAM_ EVT_DBG_Debug_Stream
 *  @{
 */

/** Message ID for EVT_DBG_Debug_Stream.  */
#define HMH_EVT_DBG_DEBUG_STREAM 0x33BCu

/** Message properties for EVT_DBG_Debug_Stream.  */
#define HMH_EVT_DBG_DEBUG_STREAM_EXTEND (HMH_EVT_DBG_DEBUG_STREAM | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Stream ID.
    See @ref _DEBUG_STREAMTYPE_DEF_ for used IDs.
*/
#define HMH_33BC_STREAM_ID_MASK 0x0FFFu
/** StreamId: Bit offset of HMH_33BC_STREAM_ID_MASK.  */
#define HMH_33BC_STREAM_ID_POS 0

/** Protocol Version.
   The protocol version used for all following data.
*/
#define HMH_33BC_PROTOCOL_MASK 0xF000u
/** Protocol: Bit offset of HMH_33BC_PROTOCOL_MASK.  */
#define HMH_33BC_PROTOCOL_POS 12


/** StreamStatus: Start / End Indication.
   This 2-bit value indicates what kind of fragment is contained in this message.
   - @ref NEXT_FRAGMENT
   - @ref FIRST_FRAGMENT
   - @ref LAST_FRAGMENT
   - @ref FULL_STREAM
*/
#define HMH_33BC_SOF_EOF_MASK 0xC000u
/** StreamStatus: Bit offset of HMH_33BC_SOF_EOF_MASK.  */
#define HMH_33BC_SOF_EOF_POS 14
/** StreamStatus: Overflow Pre-Indication.
   Indicates that at least the debug stream which would have come next was
   discarded (possibly subsequent ones too) due to a debug stream FIFO overflow.
   The flag is set only once per overflow, in the last fragment of the debug
   stream preceeding the discarded one(s).
*/
#define HMH_33BC_OVERFLOW_PRE_MASK 0x2000u
/** StreamStatus: Bit offset of HMH_33BC_OVERFLOW_PRE_MASK.  */
#define HMH_33BC_OVERFLOW_PRE_POS 13
/** StreamStatus: Stream Counter.
    Wrap-around counter incremented with each new debug stream  (not each
    fragment!), independent if it can be delivered to the mailbox or must be
    discarded by the FW due to a FIFO overflow.
    In case of an overflow (indicated by the "overflow pre-indication") the number
    of consecutively discarded streams can be derived from the stream count gap
    between the overflow indicating stream and the next delivered stream (if
    any).
*/
#define HMH_33BC_STREAM_COUNT_MASK 0x00FFu
/** StreamStatus: Bit offset of HMH_33BC_STREAM_COUNT_MASK.  */
#define HMH_33BC_STREAM_COUNT_POS 0

/** Provides debug information as configured with @ref _MSG_CMD_DBG_DEBUG_STREAM_CONFIGURE_.
    The EVTs are generated only if streaming was enabled by @ref _MSG_CMD_DBG_DEBUG_STREAM_CONTROL_.
    One EVT can contain a whole debug substream or only a fragment (see parameter StreamStatus).
    For overflow situations an "Overflow Pre-Indication" flag and a stream counter are contained.
    @note
    The debug streams are queued in a debug FIFO and then moved to the host-IF
    mailbox (if bigger than the mailbox size, then in fragments). If a debug
    stream does not fit into the FIFO because it is too full, it is discarded
    completely and the overflow flag is set in the last fragment of the
    preceeding message. A stream is either delivered to the host completely or
    discarded completely, not just single fragments of it.
*/
typedef struct
{
/* ---------------------- protocol version >= 3 ------------------------------- */
    /** Stream ID & Protocol Version.
        Bitmap, description starting at @ref HMH_33BC_STREAM_ID_MASK.
    */
    T_HMH_ParaU16 StreamId;
    /** Stream Status.
      Bitmap, description starting at @ref HMH_33BC_SOF_EOF_MASK.
    */
    T_HMH_ParaU16 StreamStatus;
    /** Tx Symbol Count.
      The 32 bit transmit symbol counter.
    */
    T_HMH_ParaU32 TxSymCount;
    /** Stream CRC.
     CRC16 over the stream's data. Only available for protocol version (see StreamId) >=3.
    */
    T_HMH_ParaU16 StreamCrc;
    /** Debug Stream Data.
    Data array of variable length. The output is as bytes in 16-bit words. \n
    The sequence of data is as follows: The first byte of the debug data
    (GHS/SOC message) is the LS Byte of the first 16-bit word.
    - [7:0] - Octet 1 of debug stream data
    - [15:8] - Octet 2 of debug stream data
    */
    T_HMH_ParaU16 Data[239];
} T_HMH_EvtDbgDebugStream;
/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_HS_TONE_CONFIGURE_ CMD_HS_Tone_Configure
 *  @{
 */

/** Message ID for CMD_HS_Tone_Configure.  */
#define HMH_CMD_HS_TONE_CONFIGURE 0x882Du

/** Message properties for CMD_HS_Tone_Configure.  */
#define HMH_CMD_HS_TONE_CONFIGURE_EXTEND (HMH_CMD_HS_TONE_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** DsTonesTransmission1: Enable/disable downstream tone for transmission 12.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_12_MASK 0x0001u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_12_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_12_POS 0
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 14.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_14_MASK 0x0002u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_14_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_14_POS 1
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 40.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_882D_ENABLE_DS_TONE_40_MASK 0x0004u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_40_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_40_POS 2
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 56.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_882D_ENABLE_DS_TONE_56_MASK 0x0008u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_56_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_56_POS 3
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 64.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_882D_ENABLE_DS_TONE_64_MASK 0x0010u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_64_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_64_POS 4
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 72.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_72_MASK 0x0020u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_72_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_72_POS 5
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 88.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_88_MASK 0x0040u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_88_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_88_POS 6
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 96.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_96_MASK 0x0080u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_96_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_96_POS 7
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 257.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_257_MASK 0x0100u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_257_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_257_POS 8
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 293.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_293_MASK 0x0200u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_293_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_293_POS 9
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 337.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_337_MASK 0x0400u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_337_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_337_POS 10
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 383.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_383_MASK 0x0800u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_383_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_383_POS 11
/** DsTonesTransmission1: Enable/disable downstream tone for transmission 511.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_511_MASK 0x1000u
/** DsTonesTransmission1: Bit offset of HMH_882D_ENABLE_DS_TONE_511_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_511_POS 12

/** UsTonesDetection1: Enable/disable upstream tone for detection 7.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_US_TONE_7_MASK 0x0001u
/** UsTonesDetection1: Bit offset of HMH_882D_ENABLE_US_TONE_7_MASK.  */
#define HMH_882D_ENABLE_US_TONE_7_POS 0
/** UsTonesDetection1: Enable/disable upstream tone for detection 9.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_882D_ENABLE_US_TONE_9_MASK 0x0002u
/** UsTonesDetection1: Bit offset of HMH_882D_ENABLE_US_TONE_9_MASK.  */
#define HMH_882D_ENABLE_US_TONE_9_POS 1
/** UsTonesDetection1: Enable/disable upstream tone for detection 17.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_882D_ENABLE_US_TONE_17_MASK 0x0004u
/** UsTonesDetection1: Bit offset of HMH_882D_ENABLE_US_TONE_17_MASK.  */
#define HMH_882D_ENABLE_US_TONE_17_POS 2
/** UsTonesDetection1: Enable/disable upstream tone for detection 25.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_882D_ENABLE_US_TONE_25_MASK 0x0008u
/** UsTonesDetection1: Bit offset of HMH_882D_ENABLE_US_TONE_25_MASK.  */
#define HMH_882D_ENABLE_US_TONE_25_POS 3
/** UsTonesDetection1: Enable/disable upstream tone for detection 37.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_US_TONE_37_MASK 0x0010u
/** UsTonesDetection1: Bit offset of HMH_882D_ENABLE_US_TONE_37_MASK.  */
#define HMH_882D_ENABLE_US_TONE_37_POS 4
/** UsTonesDetection1: Enable/disable upstream tone for detection 45.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_US_TONE_45_MASK 0x0020u
/** UsTonesDetection1: Bit offset of HMH_882D_ENABLE_US_TONE_45_MASK.  */
#define HMH_882D_ENABLE_US_TONE_45_POS 5
/** UsTonesDetection1: Enable/disable upstream tone for detection 53.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_US_TONE_53_MASK 0x0040u
/** UsTonesDetection1: Bit offset of HMH_882D_ENABLE_US_TONE_53_MASK.  */
#define HMH_882D_ENABLE_US_TONE_53_POS 6
/** UsTonesDetection1: Enable/disable upstream tone for detection 944.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_US_TONE_944_MASK 0x0080u
/** UsTonesDetection1: Bit offset of HMH_882D_ENABLE_US_TONE_944_MASK.  */
#define HMH_882D_ENABLE_US_TONE_944_POS 7
/** UsTonesDetection1: Enable/disable upstream tone for detection 972.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_US_TONE_972_MASK 0x0100u
/** UsTonesDetection1: Bit offset of HMH_882D_ENABLE_US_TONE_972_MASK.  */
#define HMH_882D_ENABLE_US_TONE_972_POS 8
/** UsTonesDetection1: Enable/disable upstream tone for detection 999.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_US_TONE_999_MASK 0x0200u
/** UsTonesDetection1: Bit offset of HMH_882D_ENABLE_US_TONE_999_MASK.  */
#define HMH_882D_ENABLE_US_TONE_999_POS 9

/** TransmissionControl: Enable/disable downstream tone set A43.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_SET_A43_MASK 0x0002u
/** TransmissionControl: Bit offset of HMH_882D_ENABLE_DS_TONE_SET_A43_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_SET_A43_POS 1
/** TransmissionControl: Enable/disable downstream tone set B43 or J43 or (B43 and J43).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_SET_BJ43_MASK 0x0008u
/** TransmissionControl: Bit offset of HMH_882D_ENABLE_DS_TONE_SET_BJ43_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_SET_BJ43_POS 3
/** TransmissionControl: Enable/disable downstream tone set C43.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_SET_C43_MASK 0x0020u
/** TransmissionControl: Bit offset of HMH_882D_ENABLE_DS_TONE_SET_C43_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_SET_C43_POS 5
/** TransmissionControl: Enable/disable downstream tone set A43c or B43c or (A43c and B43c).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_SET_AB43C_MASK 0x0080u
/** TransmissionControl: Bit offset of HMH_882D_ENABLE_DS_TONE_SET_AB43C_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_SET_AB43C_POS 7
/** TransmissionControl: Enable/disable downstream tone set V43.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_882D_ENABLE_DS_TONE_SET_V43_MASK 0x0200u
/** TransmissionControl: Bit offset of HMH_882D_ENABLE_DS_TONE_SET_V43_MASK.  */
#define HMH_882D_ENABLE_DS_TONE_SET_V43_POS 9

/** Enables/disables tones used during the handshake phase at CO and sets the attenuation
        level for them. Tone sets are covered by considering all tones belonging to them.
    Tone sets used:
    - Downstream tone set C43 = downstream tones 12 14 64
    - Downstream tone set A43 = downstream tones 40 56 64
    - Downstream tone set B43/J43 = downstream tones 72 88 96
    - Downstream tone set A43c/B43c = downstream tones 257 293 337
    - Downstream tone set V43/V43P/V43I = downstream tones 257 383 511
    - Downstream tone set V43-S/V43P-S/V43I-S = downstream tones 257 383

    - Upstream tone set C43 = upstream tones 7 9
    - Upstream tone set A43/A43c/J43/V43P = upstream tones 9 17 25
    - Upstream tone set V43P-S = upstream tones 17 25
    - Upstream tone set B43/B43c/V43I = upstream tones 37 45 53
    - Upstream tone set V43I-S = upstream tones 45 53
    - Upstream tone set V43 = upstream tones 944 972 999
    - Upstream tone set V43-S = upstream tones 944 999

@remark
To calculate the PSD level of a tone in dBm/Hz from the attenuation, it is to
be subtracted from the reference (-3.65 dBm), the result to be converted to mW
and divided by the tone spacing of 4.3125 kHz (always, also for VDSL2 profile 30a!),
then back-conversion from mW/Hz --> dBm/Hz.
*/
typedef struct
{
    /** Enable/Disable downstream tones for transmission 1.
        Bitmap, description starting at @ref HMH_882D_ENABLE_DS_TONE_12_MASK.
     */
    T_HMH_ParaU16 DsTonesTransmission1;
    /** Enable/Disable downstream tones for transmission 2 - reserved.
    */
    T_HMH_ParaU16 DsTonesTransmission2;
    /** Enable/Disable upstream tones for detection 1.
       Bitmap, description starting at @ref HMH_882D_ENABLE_US_TONE_7_MASK.
    */
    T_HMH_ParaU16 UsTonesDetection1;
    /** Enable/Disable upstream tones for detection 2 - reserved. */
    T_HMH_ParaU16 UsTonesDetection2;
    /** Transmission Control in HS.
       Bitmap, description starting at @ref HMH_882D_ENABLE_DS_TONE_SET_A43_MASK.
       Needed to avoid Interop problems.

       If the corresponding bit is set, handshake will transmit the power
       levels of the tones corresponding to the selected tone set. If the
       power levels of all tones for the selected tone set is equal, only
       one common power level for the tone set will be transmitted. If the
       power level is not equal for all tones within the selected tone set,
       the power level for every tone will be transmitted separately.

       For B43 and J43 (sharing the same bit) and A43c and B43c (sharing the
       same bit), the upstream enable bits will decide what tone set(s) should
       be used.

    */
    T_HMH_ParaU16 TransmissionControl;
/** Initial Additional DS Power Level Attenuation.
    The initial power levels of the individual HS tones as configured above are
    additionally attenuated by a common value, but the total attenuation for
    each tone remains internally limited to 58.5 dB as above.
    If the power level turns out to be too low for HS, it is increased stepwise
    by reducing the additional attenuation in 6 dB steps up to 0 dB (or even further
    if the HS power boost option is enabled (see @ref HMH_8853_GHSOPT_BOOST_ENA_MASK)
    This procedure starting with low levels shall avoid "ghost initializations"
    due to crosstalk from neighboring lines.

    - Range: 0 to 54 dB
    - Format: in units of 6dB
    - Min. Value: 0D
    - Max. Value: 9D
    - Default Value: 0D

    @note
    This parameter was added with FW w.4.3.y.z.a.
    */
    T_HMH_ParaU16 TxLevelAttSteps;
    /** DS Power Level for Tone D12.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D12_Attenuation;
    /** DS Power Level for Tone D14 - reserved.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D
    */
    T_HMH_ParaU16 D14_Attenuation;
    /** DS Power Level for Tone D40.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D40_Attenuation;
    /** DS Power Level for Tone D56.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 .. 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D56_Attenuation;
    /** DS Power Level for Tone D64.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D64_Attenuation;
    /** DS Power Level for Tone D72.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D72_Attenuation;
    /** DS Power Level for Tone D88.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D88_Attenuation;
    /** DS Power Level for Tone D96.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D96_Attenuation;
    /** DS Power Level for Tone D257.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D257_Attenuation;
    /** DS Power Level for Tone D293.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D293_Attenuation;
    /** DS Power Level for Tone D337.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D337_Attenuation;
    /** DS Power Level for Tone D383.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D383_Attenuation;
    /** DS Power Level for Tone D511.
    Attenuation relative to -3.65 dBm in multiple of 0.5 dB.

    - Range: 0 to 58.5 dB
    - Min. Value: 0D
    - Max. Value: 117D
    - Default Value: 0D

    Values > 117 will be internally limited to 117.
    */
    T_HMH_ParaU16 D511_Attenuation;
} T_HMH_CmdHsToneConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_HS_TONE_CONFIGURE_ ACK_HS_Tone_Configure
 *  @{
 */

/** Message ID for ACK_HS_Tone_Configure.  */
#define HMH_ACK_HS_TONE_CONFIGURE 0x882Du

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_HS_TONE_GROUP_SET_ CMD_HS_Tone_Group_Set
 *  @{
 */

/** Message ID for CMD_HS_Tone_Group_Set.  */
#define HMH_CMD_HS_TONE_GROUP_SET 0x882Au

/** Message properties for CMD_HS_Tone_Group_Set.  */
#define HMH_CMD_HS_TONE_GROUP_SET_EXTEND (HMH_CMD_HS_TONE_GROUP_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** ToneGroups: V43I Handshake carrier set, Bit 8.
    - Default Value: @ref VNX_DISABLE */
#define HMH_882A_HS_TONESET_V43I_MASK 0x0100u
/** ToneGroups: Bit offset of HMH_882A_HS_TONESET_V43I_MASK. */
#define HMH_882A_HS_TONESET_V43I_POS 8
/** ToneGroups: V43P Handshake carrier set, Bit 7.
    - Default Value: @ref VNX_DISABLE */
#define HMH_882A_HS_TONESET_V43P_MASK 0x0080u
/** ToneGroups: Bit offset of HMH_882A_HS_TONESET_V43P_MASK. */
#define HMH_882A_HS_TONESET_V43P_POS 7
/** ToneGroups: V43 Handshake carrier set, Bit 6.
    - Default Value: @ref VNX_DISABLE */
#define HMH_882A_HS_TONESET_V43_MASK 0x0040u
/** ToneGroups: Bit offset of HMH_882A_HS_TONESET_V43_MASK. */
#define HMH_882A_HS_TONESET_V43_POS 6
/** ToneGroups: J43 Handshake carrier set, Bit 5.
    - Default Value: @ref VNX_DISABLE */
#define HMH_882A_HS_TONESET_J43_MASK 0x0020u
/** ToneGroups: Bit offset of HMH_882A_HS_TONESET_J43_MASK. */
#define HMH_882A_HS_TONESET_J43_POS 5
/** ToneGroups: C43 Handshake carrier set, Bit 4.
    - Default Value: @ref VNX_DISABLE */
#define HMH_882A_HS_TONESET_C43_MASK 0x0010u
/** ToneGroups: Bit offset of HMH_882A_HS_TONESET_C43_MASK. */
#define HMH_882A_HS_TONESET_C43_POS 4
/** ToneGroups: B43C Handshake carrier set, Bit 3.
    - Default Value: @ref VNX_DISABLE */
#define HMH_882A_HS_TONESET_B43C_MASK 0x0008u
/** ToneGroups: Bit offset of HMH_882A_HS_TONESET_B43C_MASK. */
#define HMH_882A_HS_TONESET_B43C_POS 3
/** ToneGroups: B43 Handshake carrier set, Bit 2.
    - Default Value: @ref VNX_DISABLE */
#define HMH_882A_HS_TONESET_B43_MASK 0x0004u
/** ToneGroups: Bit offset of HMH_882A_HS_TONESET_B43_MASK. */
#define HMH_882A_HS_TONESET_B43_POS 2
/** ToneGroups: A43C Handshake carrier set, Bit 1.
    - Default Value: @ref VNX_DISABLE */
#define HMH_882A_HS_TONESET_A43C_MASK 0x0002u
/** ToneGroups: Bit offset of HMH_882A_HS_TONESET_A43C_MASK. */
#define HMH_882A_HS_TONESET_A43C_POS 1
/** ToneGroups: A43 Handshake carrier set, Bit 0.
    - Default Value: @ref VNX_ENABLE */
#define HMH_882A_HS_TONESET_A43_MASK 0x0001u
/** ToneGroups: Bit offset of HMH_882A_HS_TONESET_A43_MASK. */
#define HMH_882A_HS_TONESET_A43_POS 0

/** Selects one or more groups of tones to be used during the handshake phase.
   (See G.994.1, chapter 6 on carrier sets).

   @note
   This message is for CPE, at CO @ref _MSG_CMD_HS_TONE_CONFIGURE_ has to be used.
*/
typedef struct
{
    /** Enable/Disable Handshake Carrier sets.
        Bitmap, description starting at @ref HMH_882A_HS_TONESET_V43I_MASK.
        Values for each single bit parameter:
        - @ref VNX_ENABLE
        - @ref VNX_DISABLE
        */
    T_HMH_ParaU16 ToneGroups;
    /** GHS Tone Level Adjust.
        Adjusts the tones level of all Handshake tones belonging to tone sets 
        enabled in Parameter ToneGroups by the same amount.
        - Range: -127 dB to +8 dB
        - Resolution: 0.1 dB
        - Default: 0 dB
    */
    T_HMH_ParaS16 levelAdjust;
} T_HMH_CmdHsToneGroupSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_HS_TONE_GROUP_SET_ ACK_HS_Tone_Group_Set
 *  @{
 */

/** Message ID for ACK_HS_Tone_Group_Set.  */
#define HMH_ACK_HS_TONE_GROUP_SET 0x882Au

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_HS_VDSL2_PROFILE_CONTROL_ CMD_HS_VDSL2_Profile_Control
 *  @{
 */

/** Message ID for CMD_HS_VDSL2_Profile_Control.  */
#define HMH_CMD_HS_VDSL2_PROFILE_CONTROL 0x882Cu

/** Message properties for CMD_HS_VDSL2_Profile_Control.  */
#define HMH_CMD_HS_VDSL2_PROFILE_CONTROL_EXTEND (HMH_CMD_HS_VDSL2_PROFILE_CONTROL | PROP_VDSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** ProfileSupported: 35b, Profile Support Bit 8.
   Profile 35b
*/
#define HMH_882C_PROFILE_SUP8_MASK 0x0100u
/** ProfileSupported: Bit offset of HMH_882C_PROFILE_SUP8_MASK.  */
#define HMH_882C_PROFILE_SUP8_POS 8
/** ProfileSupported: 30a, Profile Support Bit 7.
   Profile 30a
*/
#define HMH_882C_PROFILE_SUP7_MASK 0x0080u
/** ProfileSupported: Bit offset of HMH_882C_PROFILE_SUP7_MASK.  */
#define HMH_882C_PROFILE_SUP7_POS 7
/** ProfileSupported: 17a, Profile Support Bit 6.
   Profile 17a
*/
#define HMH_882C_PROFILE_SUP6_MASK 0x0040u
/** ProfileSupported: Bit offset of HMH_882C_PROFILE_SUP6_MASK.  */
#define HMH_882C_PROFILE_SUP6_POS 6
/** ProfileSupported: 12b, Profile Support Bit 5.
   Profile 12b
*/
#define HMH_882C_PROFILE_SUP5_MASK 0x0020u
/** ProfileSupported: Bit offset of HMH_882C_PROFILE_SUP5_MASK.  */
#define HMH_882C_PROFILE_SUP5_POS 5
/** ProfileSupported: 12a, Profile Support Bit 4.
   Profile 12a
*/
#define HMH_882C_PROFILE_SUP4_MASK 0x0010u
/** ProfileSupported: Bit offset of HMH_882C_PROFILE_SUP4_MASK.  */
#define HMH_882C_PROFILE_SUP4_POS 4
/** ProfileSupported: 8d, Profile Support Bit 3.
   Profile 8d
*/
#define HMH_882C_PROFILE_SUP3_MASK 0x0008u
/** ProfileSupported: Bit offset of HMH_882C_PROFILE_SUP3_MASK.  */
#define HMH_882C_PROFILE_SUP3_POS 3
/** ProfileSupported: 8c, Profile Support Bit 2.
   Profile 8c
*/
#define HMH_882C_PROFILE_SUP2_MASK 0x0004u
/** ProfileSupported: Bit offset of HMH_882C_PROFILE_SUP2_MASK.  */
#define HMH_882C_PROFILE_SUP2_POS 2
/** ProfileSupported: 8b, Profile Support Bit 1.
   Profile 8b
*/
#define HMH_882C_PROFILE_SUP1_MASK 0x0002u
/** ProfileSupported: Bit offset of HMH_882C_PROFILE_SUP1_MASK.  */
#define HMH_882C_PROFILE_SUP1_POS 1
/** ProfileSupported: 8a, Profile Support Bit 0.
   Profile 8a
*/
#define HMH_882C_PROFILE_SUP0_MASK 0x0001u
/** ProfileSupported: Bit offset of HMH_882C_PROFILE_SUP0_MASK.  */
#define HMH_882C_PROFILE_SUP0_POS 0

/** ProfilePreferred: 35b, Profile Preferred Bit 8.
   Profile 35b
   @note
   In Handshake, the "preferred profile" parameters profilePref8...0 are used at
   the CO only.
   In addition at CO and CPE, profilePref8...0 are evaluated in TEST state
   (DMTscope) to select the symbol rate. For profile 30a 8kHz is selected, else
   4kHz.
*/
#define HMH_882C_PROFILE_PREF8_MASK 0x0100u
/** ProfilePreferred: Bit offset of HMH_882C_PROFILE_PREF8_MASK.  */
#define HMH_882C_PROFILE_PREF8_POS 8
/** ProfilePreferred: 30a, Profile Preferred Bit 7.
   Profile 30a

   @note
    See note at Profile Preferred Bit 8.
*/
#define HMH_882C_PROFILE_PREF7_MASK 0x0080u
/** ProfilePreferred: Bit offset of HMH_882C_PROFILE_PREF7_MASK.  */
#define HMH_882C_PROFILE_PREF7_POS 7
/** ProfilePreferred: 17a, Profile Preferred Bit 6.
   Profile 17a

   @note
    See note at Profile Preferred Bit 8.
*/
#define HMH_882C_PROFILE_PREF6_MASK 0x0040u
/** ProfilePreferred: Bit offset of HMH_882C_PROFILE_PREF6_MASK.  */
#define HMH_882C_PROFILE_PREF6_POS 6
/** ProfilePreferred: 12b, Profile Preferred Bit 5.
   Profile 12b

   @note
    See note at Profile Preferred Bit 8.
*/
#define HMH_882C_PROFILE_PREF5_MASK 0x0020u
/** ProfilePreferred: Bit offset of HMH_882C_PROFILE_PREF5_MASK.  */
#define HMH_882C_PROFILE_PREF5_POS 5
/** ProfilePreferred: 12a, Profile Preferred Bit 4.
   Profile 12a

   @note
    See note at Profile Preferred Bit 8.
*/
#define HMH_882C_PROFILE_PREF4_MASK 0x0010u
/** ProfilePreferred: Bit offset of HMH_882C_PROFILE_PREF4_MASK.  */
#define HMH_882C_PROFILE_PREF4_POS 4
/** ProfilePreferred: 8d, Profile Preferred Bit 3.
   Profile 8d

   @note
    See note at Profile Preferred Bit 8.
*/
#define HMH_882C_PROFILE_PREF3_MASK 0x0008u
/** ProfilePreferred: Bit offset of HMH_882C_PROFILE_PREF3_MASK.  */
#define HMH_882C_PROFILE_PREF3_POS 3
/** ProfilePreferred: 8c, Profile Preferred Bit 2.
   Profile 8c

   @note
    See note at Profile Preferred Bit 8.
*/
#define HMH_882C_PROFILE_PREF2_MASK 0x0004u
/** ProfilePreferred: Bit offset of HMH_882C_PROFILE_PREF2_MASK.  */
#define HMH_882C_PROFILE_PREF2_POS 2
/** ProfilePreferred: 8b, Profile Preferred Bit 1.
   Profile 8b

   @note
    See note at Profile Preferred Bit 8.
*/
#define HMH_882C_PROFILE_PREF1_MASK 0x0002u
/** ProfilePreferred: Bit offset of HMH_882C_PROFILE_PREF1_MASK.  */
#define HMH_882C_PROFILE_PREF1_POS 1
/** ProfilePreferred: 8a, Profile Preferred Bit 0.
   Profile 8a

   @note
    See note at Profile Preferred Bit 8.
*/
#define HMH_882C_PROFILE_PREF0_MASK 0x0001u
/** ProfilePreferred: Bit offset of HMH_882C_PROFILE_PREF0_MASK.  */
#define HMH_882C_PROFILE_PREF0_POS 0
/** AnxAUs0PsdSupportedLow: ADLU-56, Annex A US0 PSDs Supported Bit 15.
   ADLU-56
*/
#define HMH_882C_A_US0_PSD_SUP15_MASK 0x8000u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP15_MASK.  */
#define HMH_882C_A_US0_PSD_SUP15_POS 15
/** AnxAUs0PsdSupportedLow: ADLU-52, Annex A US0 PSDs Supported Bit 14.
   ADLU-52
*/
#define HMH_882C_A_US0_PSD_SUP14_MASK 0x4000u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP14_MASK.  */
#define HMH_882C_A_US0_PSD_SUP14_POS 14
/** AnxAUs0PsdSupportedLow: ADLU-48, Annex A US0 PSDs Supported Bit 13.
   ADLU-48
*/
#define HMH_882C_A_US0_PSD_SUP13_MASK 0x2000u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP13_MASK.  */
#define HMH_882C_A_US0_PSD_SUP13_POS 13
/** AnxAUs0PsdSupportedLow: ADLU-44, Annex A US0 PSDs Supported Bit 12.
   ADLU-44
*/
#define HMH_882C_A_US0_PSD_SUP12_MASK 0x1000u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP12_MASK.  */
#define HMH_882C_A_US0_PSD_SUP12_POS 12
/** AnxAUs0PsdSupportedLow: ADLU-40, Annex A US0 PSDs Supported Bit 11.
   ADLU-40
*/
#define HMH_882C_A_US0_PSD_SUP11_MASK 0x0800u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP11_MASK.  */
#define HMH_882C_A_US0_PSD_SUP11_POS 11
/** AnxAUs0PsdSupportedLow: ADLU-36, Annex A US0 PSDs Supported Bit 10.
   ADLU-36
*/
#define HMH_882C_A_US0_PSD_SUP10_MASK 0x0400u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP10_MASK.  */
#define HMH_882C_A_US0_PSD_SUP10_POS 10
/** AnxAUs0PsdSupportedLow: ADLU-32, Annex A US0 PSDs Supported Bit 9.
   ADLU-32
*/
#define HMH_882C_A_US0_PSD_SUP9_MASK 0x0200u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP9_MASK.  */
#define HMH_882C_A_US0_PSD_SUP9_POS 9
/** AnxAUs0PsdSupportedLow: EU-64, Annex A US0 PSDs Supported Bit 8.
   EU-64
*/
#define HMH_882C_A_US0_PSD_SUP8_MASK 0x0100u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP8_MASK.  */
#define HMH_882C_A_US0_PSD_SUP8_POS 8
/** AnxAUs0PsdSupportedLow: EU-60, Annex A US0 PSDs Supported Bit 7.
   EU-60
*/
#define HMH_882C_A_US0_PSD_SUP7_MASK 0x0080u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP7_MASK.  */
#define HMH_882C_A_US0_PSD_SUP7_POS 7
/** AnxAUs0PsdSupportedLow: EU-56, Annex A US0 PSDs Supported Bit 6.
   EU-56
*/
#define HMH_882C_A_US0_PSD_SUP6_MASK 0x0040u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP6_MASK.  */
#define HMH_882C_A_US0_PSD_SUP6_POS 6
/** AnxAUs0PsdSupportedLow: EU-52, Annex A US0 PSDs Supported Bit 5.
   EU-52
*/
#define HMH_882C_A_US0_PSD_SUP5_MASK 0x0020u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP5_MASK.  */
#define HMH_882C_A_US0_PSD_SUP5_POS 5
/** AnxAUs0PsdSupportedLow: EU-48, Annex A US0 PSDs Supported Bit 4.
   EU-48
*/
#define HMH_882C_A_US0_PSD_SUP4_MASK 0x0010u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP4_MASK.  */
#define HMH_882C_A_US0_PSD_SUP4_POS 4
/** AnxAUs0PsdSupportedLow: EU-44, Annex A US0 PSDs Supported Bit 3.
   EU-44
*/
#define HMH_882C_A_US0_PSD_SUP3_MASK 0x0008u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP3_MASK.  */
#define HMH_882C_A_US0_PSD_SUP3_POS 3
/** AnxAUs0PsdSupportedLow: EU-40, Annex A US0 PSDs Supported Bit 2.
   EU-40
*/
#define HMH_882C_A_US0_PSD_SUP2_MASK 0x0004u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP2_MASK.  */
#define HMH_882C_A_US0_PSD_SUP2_POS 2
/** AnxAUs0PsdSupportedLow: EU-36, Annex A US0 PSDs Supported Bit 1.
   EU-36
*/
#define HMH_882C_A_US0_PSD_SUP1_MASK 0x0002u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP1_MASK.  */
#define HMH_882C_A_US0_PSD_SUP1_POS 1
/** AnxAUs0PsdSupportedLow: EU-32, Annex A US0 PSDs Supported Bit 0.
   EU-32
*/
#define HMH_882C_A_US0_PSD_SUP0_MASK 0x0001u
/** AnxAUs0PsdSupportedLow: Bit offset of HMH_882C_A_US0_PSD_SUP0_MASK.  */
#define HMH_882C_A_US0_PSD_SUP0_POS 0
/** AnxAUs0PsdSupportedHigh: ADLU-128, Annex A US0 PSDs Supported Bit 21.
   ADLU-128
*/
#define HMH_882C_A_US0_PSD_SUP21_MASK 0x0020u
/** AnxAUs0PsdSupportedHigh: Bit offset of HMH_882C_A_US0_PSD_SUP21_MASK.  */
#define HMH_882C_A_US0_PSD_SUP21_POS 5
/** AnxAUs0PsdSupportedHigh: EU-128, Annex A US0 PSDs Supported Bit 20.
   EU-128
*/
#define HMH_882C_A_US0_PSD_SUP20_MASK 0x0010u
/** AnxAUs0PsdSupportedHigh: Bit offset of HMH_882C_A_US0_PSD_SUP20_MASK.  */
#define HMH_882C_A_US0_PSD_SUP20_POS 4
/** AnxAUs0PsdSupportedHigh: 17a Profile, Annex A US0 PSDs Supported Bit 19.
   US0 in 17a Profile
*/
#define HMH_882C_A_US0_PSD_SUP19_MASK 0x0008u
/** AnxAUs0PsdSupportedHigh: Bit offset of HMH_882C_A_US0_PSD_SUP19_MASK.  */
#define HMH_882C_A_US0_PSD_SUP19_POS 3
/** AnxAUs0PsdSupportedHigh: 12b Profile, Annex A US0 PSDs Supported Bit 18.
   US0 in 12b Profile
*/
#define HMH_882C_A_US0_PSD_SUP18_MASK 0x0004u
/** AnxAUs0PsdSupportedHigh: Bit offset of HMH_882C_A_US0_PSD_SUP18_MASK.  */
#define HMH_882C_A_US0_PSD_SUP18_POS 2
/** AnxAUs0PsdSupportedHigh: ADLU-64, Annex A US0 PSDs Supported Bit 17.
   ADLU-64
*/
#define HMH_882C_A_US0_PSD_SUP17_MASK 0x0002u
/** AnxAUs0PsdSupportedHigh: Bit offset of HMH_882C_A_US0_PSD_SUP17_MASK.  */
#define HMH_882C_A_US0_PSD_SUP17_POS 1
/** AnxAUs0PsdSupportedHigh: ADLU-60, Annex A US0 PSDs Supported Bit 16.
   ADLU-60
*/
#define HMH_882C_A_US0_PSD_SUP16_MASK 0x0001u
/** AnxAUs0PsdSupportedHigh: Bit offset of HMH_882C_A_US0_PSD_SUP16_MASK.  */
#define HMH_882C_A_US0_PSD_SUP16_POS 0
/** AnxAUs0PsdPreferredLow: ADLU-56, Annex A US0 PSDs Preferred Bit 15.
   ADLU-56
*/
#define HMH_882C_A_US0_PSD_PREF15_MASK 0x8000u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF15_MASK.  */
#define HMH_882C_A_US0_PSD_PREF15_POS 15
/** AnxAUs0PsdPreferredLow: ADLU-52, Annex A US0 PSDs Preferred Bit 14.
   ADLU-52
*/
#define HMH_882C_A_US0_PSD_PREF14_MASK 0x4000u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF14_MASK.  */
#define HMH_882C_A_US0_PSD_PREF14_POS 14
/** AnxAUs0PsdPreferredLow: ADLU-48, Annex A US0 PSDs Preferred Bit 13.
   ADLU-48
*/
#define HMH_882C_A_US0_PSD_PREF13_MASK 0x2000u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF13_MASK.  */
#define HMH_882C_A_US0_PSD_PREF13_POS 13
/** AnxAUs0PsdPreferredLow: ADLU-44, Annex A US0 PSDs Preferred Bit 12.
   ADLU-44
*/
#define HMH_882C_A_US0_PSD_PREF12_MASK 0x1000u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF12_MASK.  */
#define HMH_882C_A_US0_PSD_PREF12_POS 12
/** AnxAUs0PsdPreferredLow: ADLU-40, Annex A US0 PSDs Preferred Bit 11.
   ADLU-40
*/
#define HMH_882C_A_US0_PSD_PREF11_MASK 0x0800u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF11_MASK.  */
#define HMH_882C_A_US0_PSD_PREF11_POS 11
/** AnxAUs0PsdPreferredLow: ADLU-36, Annex A US0 PSDs Preferred Bit 10.
   ADLU-36
*/
#define HMH_882C_A_US0_PSD_PREF10_MASK 0x0400u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF10_MASK.  */
#define HMH_882C_A_US0_PSD_PREF10_POS 10
/** AnxAUs0PsdPreferredLow: ADLU-32, Annex A US0 PSDs Preferred Bit 9.
   ADLU-32
*/
#define HMH_882C_A_US0_PSD_PREF9_MASK 0x0200u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF9_MASK.  */
#define HMH_882C_A_US0_PSD_PREF9_POS 9
/** AnxAUs0PsdPreferredLow: EU-64, Annex A US0 PSDs Preferred Bit 8.
   EU-64
*/
#define HMH_882C_A_US0_PSD_PREF8_MASK 0x0100u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF8_MASK.  */
#define HMH_882C_A_US0_PSD_PREF8_POS 8
/** AnxAUs0PsdPreferredLow: EU-60, Annex A US0 PSDs Preferred Bit 7.
   EU-60
*/
#define HMH_882C_A_US0_PSD_PREF7_MASK 0x0080u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF7_MASK.  */
#define HMH_882C_A_US0_PSD_PREF7_POS 7
/** AnxAUs0PsdPreferredLow: EU-56, Annex A US0 PSDs Preferred Bit 6.
   EU-56
*/
#define HMH_882C_A_US0_PSD_PREF6_MASK 0x0040u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF6_MASK.  */
#define HMH_882C_A_US0_PSD_PREF6_POS 6
/** AnxAUs0PsdPreferredLow: EU-52, Annex A US0 PSDs Preferred Bit 5.
   EU-52
*/
#define HMH_882C_A_US0_PSD_PREF5_MASK 0x0020u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF5_MASK.  */
#define HMH_882C_A_US0_PSD_PREF5_POS 5
/** AnxAUs0PsdPreferredLow: EU-48, Annex A US0 PSDs Preferred Bit 4.
   EU-48
*/
#define HMH_882C_A_US0_PSD_PREF4_MASK 0x0010u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF4_MASK.  */
#define HMH_882C_A_US0_PSD_PREF4_POS 4
/** AnxAUs0PsdPreferredLow: EU-44, Annex A US0 PSDs Preferred Bit 3.
   EU-44
*/
#define HMH_882C_A_US0_PSD_PREF3_MASK 0x0008u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF3_MASK.  */
#define HMH_882C_A_US0_PSD_PREF3_POS 3
/** AnxAUs0PsdPreferredLow: EU-40, Annex A US0 PSDs Preferred Bit 2.
   EU-40
*/
#define HMH_882C_A_US0_PSD_PREF2_MASK 0x0004u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF2_MASK.  */
#define HMH_882C_A_US0_PSD_PREF2_POS 2
/** AnxAUs0PsdPreferredLow: EU-36, Annex A US0 PSDs Preferred Bit 1.
   EU-36
*/
#define HMH_882C_A_US0_PSD_PREF1_MASK 0x0002u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF1_MASK.  */
#define HMH_882C_A_US0_PSD_PREF1_POS 1
/** AnxAUs0PsdPreferredLow: EU-32, Annex A US0 PSDs Preferred Bit 0.
   EU-32
*/
#define HMH_882C_A_US0_PSD_PREF0_MASK 0x0001u
/** AnxAUs0PsdPreferredLow: Bit offset of HMH_882C_A_US0_PSD_PREF0_MASK.  */
#define HMH_882C_A_US0_PSD_PREF0_POS 0
/** AnxAUs0PsdPreferredHigh: ADLU-128, Annex A US0 PSDs Preferred Bit 21.
   ADLU-128
*/
#define HMH_882C_A_US0_PSD_PREF21_MASK 0x0020u
/** AnxAUs0PsdPreferredHigh: Bit offset of HMH_882C_A_US0_PSD_PREF21_MASK.  */
#define HMH_882C_A_US0_PSD_PREF21_POS 5
/** AnxAUs0PsdPreferredHigh: EU-128, Annex A US0 PSDs Preferred Bit 20.
   EU-128
*/
#define HMH_882C_A_US0_PSD_PREF20_MASK 0x0010u
/** AnxAUs0PsdPreferredHigh: Bit offset of HMH_882C_A_US0_PSD_PREF20_MASK.  */
#define HMH_882C_A_US0_PSD_PREF20_POS 4
/** AnxAUs0PsdPreferredHigh: Reserved. */
#define HMH_882C_A_US0_PSD_PREF19_MASK 0x0008u
/** AnxAUs0PsdPreferredHigh: Bit offset of HMH_882C_A_US0_PSD_PREF19_MASK.  */
#define HMH_882C_A_US0_PSD_PREF19_POS 3
/** AnxAUs0PsdPreferredHigh: Reserved.*/
#define HMH_882C_A_US0_PSD_PREF18_MASK 0x0004u
/** AnxAUs0PsdPreferredHigh: Bit offset of HMH_882C_A_US0_PSD_PREF18_MASK.  */
#define HMH_882C_A_US0_PSD_PREF18_POS 2
/** AnxAUs0PsdPreferredHigh: ADLU-64, Annex A US0 PSDs Preferred Bit 17.
   ADLU-64
*/
#define HMH_882C_A_US0_PSD_PREF17_MASK 0x0002u
/** AnxAUs0PsdPreferredHigh: Bit offset of HMH_882C_A_US0_PSD_PREF17_MASK.  */
#define HMH_882C_A_US0_PSD_PREF17_POS 1
/** AnxAUs0PsdPreferredHigh: ADLU-60, Annex A US0 PSDs Preferred Bit 16.
   ADLU-60
*/
#define HMH_882C_A_US0_PSD_PREF16_MASK 0x0001u
/** AnxAUs0PsdPreferredHigh: Bit offset of HMH_882C_A_US0_PSD_PREF16_MASK.  */
#define HMH_882C_A_US0_PSD_PREF16_POS 0
/** AnxBUs0PsdSupported: 17a Profile, Annex B US0 PSDs Supported Bit 4.
   US0 in 17a Profile
*/
#define HMH_882C_B_US0_PSD_SUP4_MASK 0x0010u
/** AnxBUs0PsdSupported: Bit offset of HMH_882C_B_US0_PSD_SUP4_MASK.  */
#define HMH_882C_B_US0_PSD_SUP4_POS 4
/** AnxBUs0PsdSupported: 12b Profile, Annex B US0 PSDs Supported Bit 3.
   US0 in 12b Profile
*/
#define HMH_882C_B_US0_PSD_SUP3_MASK 0x0008u
/** AnxBUs0PsdSupported: Bit offset of HMH_882C_B_US0_PSD_SUP3_MASK.  */
#define HMH_882C_B_US0_PSD_SUP3_POS 3
/** AnxBUs0PsdSupported: US0 In 120 to 276 kHz, Annex B US0 PSDs Supported Bit 2.
   US0 In 120 to 276kHz (ADSL Annex B)
*/
#define HMH_882C_B_US0_PSD_SUP2_MASK 0x0004u
/** AnxBUs0PsdSupported: Bit offset of HMH_882C_B_US0_PSD_SUP2_MASK.  */
#define HMH_882C_B_US0_PSD_SUP2_POS 2
/** AnxBUs0PsdSupported: US0 In 25 to 276 kHz, Annex B US0 PSDs Supported Bit 1.
   US0 In 25 to 276 kHz (ADSL Annex M)
*/
#define HMH_882C_B_US0_PSD_SUP1_MASK 0x0002u
/** AnxBUs0PsdSupported: Bit offset of HMH_882C_B_US0_PSD_SUP1_MASK.  */
#define HMH_882C_B_US0_PSD_SUP1_POS 1
/** AnxBUs0PsdSupported: US0 In 25 to 138 kHz, Annex B US0 PSDs Supported Bit 0.
   US0 In 25 to 138 kHz (ADSL Annex A)
*/
#define HMH_882C_B_US0_PSD_SUP0_MASK 0x0001u
/** AnxBUs0PsdSupported: Bit offset of HMH_882C_B_US0_PSD_SUP0_MASK.  */
#define HMH_882C_B_US0_PSD_SUP0_POS 0
/** AnxBUs0PsdPreferred: US0 In 120 to 276 kHz, Annex B US0 PSDs Preferred Bit 2.
   US0 In 120 to 276kHz (ADSL Annex B)
*/
#define HMH_882C_B_US0_PSD_PREF2_MASK 0x0004u
/** AnxBUs0PsdPreferred: Bit offset of HMH_882C_B_US0_PSD_PREF2_MASK.  */
#define HMH_882C_B_US0_PSD_PREF2_POS 2
/** AnxBUs0PsdPreferred: US0 In 25 to 276 kHz, Annex B US0 PSDs Preferred Bit 1.
   US0 In 25 to 276 kHz (ADSL Annex M)
*/
#define HMH_882C_B_US0_PSD_PREF1_MASK 0x0002u
/** AnxBUs0PsdPreferred: Bit offset of HMH_882C_B_US0_PSD_PREF1_MASK.  */
#define HMH_882C_B_US0_PSD_PREF1_POS 1
/** AnxBUs0PsdPreferred: US0 In 25 to 138 kHz, Annex B US0 PSDs Preferred Bit 0.
   US0 In 25 to 138 kHz (ADSL Annex A)
*/
#define HMH_882C_B_US0_PSD_PREF0_MASK 0x0001u
/** AnxBUs0PsdPreferred: Bit offset of HMH_882C_B_US0_PSD_PREF0_MASK.  */
#define HMH_882C_B_US0_PSD_PREF0_POS 0
/** AnxCUs0PsdSupported: 17a Profile, Annex C US0 PSDs Supported Bit 13.
   US0 in 17a Profile
*/
#define HMH_882C_C_US0_PSD_SUP13_MASK 0x2000u
/** AnxCUs0PsdSupported: Bit offset of HMH_882C_C_US0_PSD_SUP13_MASK.  */
#define HMH_882C_C_US0_PSD_SUP13_POS 13
/** AnxCUs0PsdSupported: 12b Profile, Annex C US0 PSDs Supported Bit 12.
   US0 in 12b Profile
*/
#define HMH_882C_C_US0_PSD_SUP12_MASK 0x1000u
/** AnxCUs0PsdSupported: Bit offset of HMH_882C_C_US0_PSD_SUP12_MASK.  */
#define HMH_882C_C_US0_PSD_SUP12_POS 12
/** AnxCUs0PsdSupported: US0 In 25 to 276 kHz, Annex C US0 PSDs Supported Bit 5.
   Type co
*/
#define HMH_882C_C_US0_PSD_SUP5_MASK 0x0020u
/** AnxCUs0PsdSupported: Bit offset of HMH_882C_C_US0_PSD_SUP5_MASK.  */
#define HMH_882C_C_US0_PSD_SUP5_POS 5
/** AnxCUs0PsdSupported: US0 In 25 to 138 kHz, Annex C US0 PSDs Supported Bit 4.
   Type co
*/
#define HMH_882C_C_US0_PSD_SUP4_MASK 0x0010u
/** AnxCUs0PsdSupported: Bit offset of HMH_882C_C_US0_PSD_SUP4_MASK.  */
#define HMH_882C_C_US0_PSD_SUP4_POS 4
/** AnxCUs0PsdSupported: US0 In 25 to 276kHz, Annex C US0 PSDs Supported Bit 1.
   Type b
*/
#define HMH_882C_C_US0_PSD_SUP1_MASK 0x0002u
/** AnxCUs0PsdSupported: Bit offset of HMH_882C_C_US0_PSD_SUP1_MASK.  */
#define HMH_882C_C_US0_PSD_SUP1_POS 1
/** AnxCUs0PsdSupported: US0 In 25 to 138 kHz, Annex C US0 PSDs Supported Bit 0.
   Type b
*/
#define HMH_882C_C_US0_PSD_SUP0_MASK 0x0001u
/** AnxCUs0PsdSupported: Bit offset of HMH_882C_C_US0_PSD_SUP0_MASK.  */
#define HMH_882C_C_US0_PSD_SUP0_POS 0
/** AnxCUs0PsdPreferred: US0 In 25 to 276 kHz, Annex C US0 PSDs Preferred Bit 5.
   Type co
*/
#define HMH_882C_C_US0_PSD_PREF5_MASK 0x0020u
/** AnxCUs0PsdPreferred: Bit offset of HMH_882C_C_US0_PSD_PREF5_MASK.  */
#define HMH_882C_C_US0_PSD_PREF5_POS 5
/** AnxCUs0PsdPreferred: US0 In 25 to 138 kHz, Annex C US0 PSDs Preferred Bit 4.
   Type co
*/
#define HMH_882C_C_US0_PSD_PREF4_MASK 0x0010u
/** AnxCUs0PsdPreferred: Bit offset of HMH_882C_C_US0_PSD_PREF4_MASK.  */
#define HMH_882C_C_US0_PSD_PREF4_POS 4
/** AnxCUs0PsdPreferred: US0 In 25 to 276kHz, Annex C US0 PSDs Preferred Bit 1.
   Type b
*/
#define HMH_882C_C_US0_PSD_PREF1_MASK 0x0002u
/** AnxCUs0PsdPreferred: Bit offset of HMH_882C_C_US0_PSD_PREF1_MASK.  */
#define HMH_882C_C_US0_PSD_PREF1_POS 1
/** AnxCUs0PsdPreferred: US0 In 25 to 138 kHz, Annex C US0 PSDs Preferred Bit 0.
   Type b
*/
#define HMH_882C_C_US0_PSD_PREF0_MASK 0x0001u
/** AnxCUs0PsdPreferred: Bit offset of HMH_882C_C_US0_PSD_PREF0_MASK.  */
#define HMH_882C_C_US0_PSD_PREF0_POS 0
/** Configures the profile settings to be used for the handshake phase. (See
   G.994.1 Amendment 4 [11], NPAR(3) coding).

   @note
   - All "support" bits should be set to "Enable".
   - All "preferred" bits are for CO only. "Preferred" actually means here
     "selected", only one selection is possible per kind (if split into High
     and Low word, then one over both).
*/
typedef struct
{
   /** ProfileSupported.
       Bitmap, description starting at @ref HMH_882C_PROFILE_SUP8_MASK.
       - Default Value: 0x017F
   */
   T_HMH_ParaU16 ProfileSupported;
   /** ProfilePreferred (CO only).
       Bitmap, description starting at @ref HMH_882C_PROFILE_PREF8_MASK.
       - Default Value: 0x0040
   */
   T_HMH_ParaU16 ProfilePreferred;
   /** AnxAUs0PsdSupportedLow.
       Bitmap, description starting at @ref HMH_882C_A_US0_PSD_SUP15_MASK.
       - Default Value: 0xFFFF
   */
   T_HMH_ParaU16 AnxAUs0PsdSupportedLow;
   /** AnxAUs0PsdSupportedHigh.
       Bitmap, description starting at @ref HMH_882C_A_US0_PSD_SUP21_MASK.
       - Default Value: 0x003F
   */
   T_HMH_ParaU16 AnxAUs0PsdSupportedHigh;
   /** AnxAUs0PsdPreferredLow (CO only).
       Bitmap, description starting at @ref HMH_882C_A_US0_PSD_PREF15_MASK.
       - Default Value: 0x0000
   */
   T_HMH_ParaU16 AnxAUs0PsdPreferredLow;
   /** AnxAUs0PsdPreferredHigh (CO only).
       Bitmap, description starting at @ref HMH_882C_A_US0_PSD_PREF21_MASK.
       - Default Value: 0x0000
   */
   T_HMH_ParaU16 AnxAUs0PsdPreferredHigh;
   /** AnxBUs0PsdSupported.
       Bitmap, description starting at @ref HMH_882C_B_US0_PSD_SUP4_MASK.
       - Default Value: 0x001F
   */
   T_HMH_ParaU16 AnxBUs0PsdSupported;
   /** AnxBUs0PsdPreferred (CO only).
       Bitmap, description starting at @ref HMH_882C_B_US0_PSD_PREF2_MASK.
       - Default Value: 0x0001
   */
   T_HMH_ParaU16 AnxBUs0PsdPreferred;
   /** AnxCUs0PsdSupported.
       Bitmap, description starting at @ref HMH_882C_C_US0_PSD_SUP13_MASK.
       - Default Value: 0x3033
   */
   T_HMH_ParaU16 AnxCUs0PsdSupported;
   /** AnxCUs0PsdPreferred (CO only).
       Bitmap, description starting at @ref HMH_882C_C_US0_PSD_PREF5_MASK.
       - Default Value: 0x0000
   */
   T_HMH_ParaU16 AnxCUs0PsdPreferred;
} T_HMH_CmdHsVdsl2ProfileControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_HS_VDSL2_PROFILE_CONTROL_ ACK_HS_VDSL2_Profile_Control
 *  @{
 */

/** Message ID for ACK_HS_VDSL2_Profile_Control.  */
#define HMH_ACK_HS_VDSL2_PROFILE_CONTROL 0x882Cu

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_HS_FAST_PROFILE_CONTROL_ CMD_HS_FAST_Profile_Control
 *  @{
 */

/** Message ID for CMD_HS_FAST_Profile_Control.  */
#define HMH_CMD_HS_FAST_PROFILE_CONTROL 0x8F00u

/** Message properties for CMD_HS_FAST_Profile_Control.  */
#define HMH_CMD_HS_FAST_PROFILE_CONTROL_EXTEND (HMH_CMD_HS_FAST_PROFILE_CONTROL | PROP_FAST | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/* Add new future 212 MHz Profiles here ... */
/** ProfileSupported: 212c, Profile Support Bit 9.
Profile 212c
*/
#define HMH_8F00_PROFILE_SUP9_MASK 0x0200u
/** ProfileSupported: Bit offset of HMH_8F00_PROFILE_SUP9_MASK.  */
#define HMH_8F00_PROFILE_SUP9_POS 9
/** ProfileSupported: 212a, Profile Support Bit 8.
Profile 212a
*/
#define HMH_8F00_PROFILE_SUP8_MASK 0x0100u
/** ProfileSupported: Bit offset of HMH_8F00_PROFILE_SUP8_MASK.  */
#define HMH_8F00_PROFILE_SUP8_POS 8

/* Keep bits 3 to 7 reserved for possible future 106 MHz Profiles. */
/** ProfileSupported: 106c, Profile Support Bit 2.
Profile 106c
*/
#define HMH_8F00_PROFILE_SUP2_MASK 0x0004u
/** ProfileSupported: Bit offset of HMH_8F00_PROFILE_SUP2_MASK.  */
#define HMH_8F00_PROFILE_SUP2_POS 2

/** ProfileSupported: 106b, Profile Support Bit 1.
Profile 106b
*/
#define HMH_8F00_PROFILE_SUP1_MASK 0x0002u
/** ProfileSupported: Bit offset of HMH_8F00_PROFILE_SUP1_MASK.  */
#define HMH_8F00_PROFILE_SUP1_POS 1

/** ProfileSupported: 106a, Profile Support Bit 0.
   Profile 106a
*/
#define HMH_8F00_PROFILE_SUP0_MASK 0x0001u
/** ProfileSupported: Bit offset of HMH_8F00_PROFILE_SUP0_MASK.  */
#define HMH_8F00_PROFILE_SUP0_POS 0

/** ProfilePreferred: 212c, Profile Preferred Bit 9.
    Profile 212c
*/
#define HMH_8F00_PROFILE_PREF9_MASK 0x0200u
/** ProfilePreferred: Bit offset of HMH_8F00_PROFILE_PREF9_MASK.  */
#define HMH_8F00_PROFILE_PREF9_POS 9
/** ProfilePreferred: 212a, Profile Preferred Bit 8.
    Profile 212a
*/
#define HMH_8F00_PROFILE_PREF8_MASK 0x0100u
/** ProfilePreferred: Bit offset of HMH_8F00_PROFILE_PREF8_MASK.  */
#define HMH_8F00_PROFILE_PREF8_POS 8

/** ProfilePreferred: 106c, Profile Preferred Bit 2.
    Profile 106c
*/
#define HMH_8F00_PROFILE_PREF2_MASK 0x0004u
/** ProfilePreferred: Bit offset of HMH_8F00_PROFILE_PREF2_MASK.  */
#define HMH_8F00_PROFILE_PREF2_POS 2
/** ProfilePreferred: 106b, Profile Preferred Bit 1.
    Profile 106b
*/
#define HMH_8F00_PROFILE_PREF1_MASK 0x0002u
/** ProfilePreferred: Bit offset of HMH_8F00_PROFILE_PREF1_MASK.  */
#define HMH_8F00_PROFILE_PREF1_POS 1
/** ProfilePreferred: 106a, Profile Preferred Bit 0.
    Profile 106a
*/
#define HMH_8F00_PROFILE_PREF0_MASK 0x0001u
/** ProfilePreferred: Bit offset of HMH_8F00_PROFILE_PREF0_MASK.  */
#define HMH_8F00_PROFILE_PREF0_POS 0

/** Configures the profile settings to be used for the handshake phase. (See
G.9701 Amd2 chapter on G.994.1 phase, PROFILES parameter, NPAR(3) coding).

@note
All "support" bits should be set to "Enable".
*/
typedef struct
{
   /** ProfileSupported.
       Bitmap, description starting at @ref HMH_8F00_PROFILE_SUP9_MASK.
       - Default Value: 0x0003
   */
   T_HMH_ParaU16 ProfileSupported;
   /** ProfilePreferred (FTU-O only).
       Bitmap, description starting at @ref HMH_8F00_PROFILE_PREF2_MASK.
       Only one bit must be set, "preferred" does actually mean here "selected".
       - Default Value: 0x0001
   */
   T_HMH_ParaU16 ProfilePreferred;
} T_HMH_CmdHsFastProfileControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_HS_FAST_PROFILE_CONTROL_ ACK_HS_FAST_Profile_Control
 *  @{
 */

/** Message ID for ACK_HS_FAST_Profile_Control.  */
#define HMH_ACK_HS_FAST_PROFILE_CONTROL 0x8F00u

/** @} */





/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SYS_VENDOR_ID_NE_SET_ CMD_Sys_Vendor_ID_NE_Set
 *  @{
 */

/** Message ID for CMD_Sys_Vendor_ID_NE_Set.  */
#define HMH_CMD_SYS_VENDOR_ID_NE_SET 0x8338u

/** Message properties for CMD_Sys_Vendor_ID_NE_Set.  */
#define HMH_CMD_SYS_VENDOR_ID_NE_SET_EXTEND (HMH_CMD_SYS_VENDOR_ID_NE_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Sets the in System Vendor ID at the near-end xTU.  */
typedef struct
{
   /** System Vendor ID.
   System Vendor ID according to sections 7.4.3/4 of G997.1 and 7.13.2.1/2 of G.997.2.

   By default the system vendor ID is initialized like the G994 vendor ID,
   except the vendor specific info, which is set to zero.

   @note
   Byte Sequence: For all inventory configuration messages, the first octet of
   the eoc command parameter (sent also over the line first) is contained in
   bits 7:0 of the message, the second one in bits 15:8. \n
   Example: In CMD_Sys_Vendor_ID_NE_Set the first octet of the system vendor ID
   corresponds to the most significant byte of the T.35 country code (16 bit parameter),
   it has to be written into bits 7:0, the least significant byte of it goes
   into bits 15:8 of the first 16-bit word, etc.
   */
   T_HMH_ParaU16 SysVendorId[4];
} T_HMH_CmdSysVendorIdNeSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SYS_VENDOR_ID_NE_SET_ ACK_Sys_Vendor_ID_NE_Set
 *  @{
 */

/** Message ID for ACK_Sys_Vendor_ID_NE_Set.  */
#define HMH_ACK_SYS_VENDOR_ID_NE_SET 0x8338u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SYS_VENDOR_VERSION_NUM_NE_SET_ CMD_Sys_Vendor_Version_Num_NE_Set
 *  @{
 */

/** Message ID for CMD_Sys_Vendor_Version_Num_NE_Set.  */
#define HMH_CMD_SYS_VENDOR_VERSION_NUM_NE_SET 0x833Au

/** Message properties for CMD_Sys_Vendor_Version_Num_NE_Set.  */
#define HMH_CMD_SYS_VENDOR_VERSION_NUM_NE_SET_EXTEND (HMH_CMD_SYS_VENDOR_VERSION_NUM_NE_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Sets the in system vendor version number at the near-end xTU. \n
   (Sections 7.4.5/6 of G997.1 and 7.13.1.3/4 of G.997.2.) */
typedef struct
{
   /** System Vendor Version Number.
   G.997.2 defines the parameter as string of up to 16 ASCII characters), 
   structured as <FW version><space><FTU-Model>. 
   Each byte of VersionNum contains the ASCII value of one character
   The byte order is as described in @ref _MSG_CMD_SYS_VENDOR_ID_NE_SET_.
   - Default value: Sized as <8 chars><1char><6 chars><\0 =EndOfString>
    <FW Version >= hex2str(FwVersionHigh) where T_HMH_ParaU32 FwVersionHigh is 
                   the one from ACK_Version_Info_Get.
    <FTU model>="VRX61x"
   */
   T_HMH_ParaU16 VersionNum[8];
} T_HMH_CmdSysVendorVersionNumNeSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SYS_VENDOR_VERSION_NUM_NE_SET_ ACK_Sys_Vendor_Version_Num_NE_Set
 *  @{
 */

/** Message ID for ACK_Sys_Vendor_Version_Num_NE_Set.  */
#define HMH_ACK_SYS_VENDOR_VERSION_NUM_NE_SET 0x833Au

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SYS_VENDOR_SERIAL_NUM_NE_SET_ CMD_Sys_Vendor_Serial_Num_NE_Set
 *  @{
 */

/** Message ID for CMD_Sys_Vendor_Serial_Num_NE_Set.  */
#define HMH_CMD_SYS_VENDOR_SERIAL_NUM_NE_SET 0x8339u

/** Message properties for CMD_Sys_Vendor_Serial_Num_NE_Set.  */
#define HMH_CMD_SYS_VENDOR_SERIAL_NUM_NE_SET_EXTEND (HMH_CMD_SYS_VENDOR_SERIAL_NUM_NE_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Sets the system vendor serial number at the near-end xTU. \n
   (Sections 7.4.7/8 of G997.1 and 7.13.2.3/4 of G.997.2.) */
typedef struct
{
   /** System Vendor Serial Number.
    The byte order is as described in @ref _MSG_CMD_SYS_VENDOR_ID_NE_SET_.

   G.997.2 defines the parameter as string of up to 32 ASCII characters), 
   structured as <NT/DP serial number><space><NT/DP model><space><FW version><space><FW Version>. 
   Each byte of SerialNum contains the ASCII value of one character
   The byte order is as described in @ref _MSG_CMD_SYS_VENDOR_ID_NE_SET_.
   - Default value: Sized as 
     <15 chars><1char><6 chars><1char><8 chars><\0 =EndOfString>
     with 

     <NT/DP serial number>="123456789abcdef"    
     <NT/DP model>="VRX61x"
     <FW Version >= hex2str(FwVersionHigh) where T_HMH_ParaU32 FwVersionHigh is 
                the one from ACK_Version_Info_Get.
    */
   T_HMH_ParaU16 SerialNum[16];
} T_HMH_CmdSysVendorSerialNumNeSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SYS_VENDOR_SERIAL_NUM_NE_SET_ ACK_Sys_Vendor_Serial_Num_NE_Set
 *  @{
 */

/** Message ID for ACK_Sys_Vendor_Serial_Num_NE_Set.  */
#define HMH_ACK_SYS_VENDOR_SERIAL_NUM_NE_SET 0x8339u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_AUX_INVENTORY_INFO_NE_SET_ CMD_Aux_Inventory_Info_NE_Set
 *  @{
 */

/** Message ID for CMD_Aux_Inventory_Info_NE_Set.  */
#define HMH_CMD_AUX_INVENTORY_INFO_NE_SET 0x8342u

/** Message properties for CMD_Aux_Inventory_Info_NE_Set.  */
#define HMH_CMD_AUX_INVENTORY_INFO_NE_SET_EXTEND (HMH_CMD_AUX_INVENTORY_INFO_NE_SET | PROP_FAST | PROP_VDSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Sets auxiliary inventory information at the near-end xTU. \n
   (Sections 11.2.3.6 of G993.2 and 11.2.2.10 of G.9701.) */
typedef struct
{
   /** Auxiliary Inventory Information.

   Up to 64 octets of auxiliary inventory information according to 11.2.3.6 of
   G993.2. \n
   - Default Value: 0 ;(all bytes zero)
   */
   T_HMH_ParaU16 AuxInfo[32];
} T_HMH_CmdAuxInventoryInfoNeSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AUX_INVENTORY_INFO_NE_SET_ ACK_Aux_Inventory_Info_NE_Set
 *  @{
 */

/** Message ID for ACK_Aux_Inventory_Info_NE_Set.  */
#define HMH_ACK_AUX_INVENTORY_INFO_NE_SET 0x8342u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_VENDOR_ID_NE_GET_ CMD_Vendor_ID_NE_Get
 *  @{
 */

/** Message ID for CMD_Vendor_ID_NE_Get.  */
#define HMH_CMD_VENDOR_ID_NE_GET 0x0340u

/** Message properties for CMD_Vendor_ID_NE_Get.  */
#define HMH_CMD_VENDOR_ID_NE_GET_EXTEND (HMH_CMD_VENDOR_ID_NE_GET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Reads the G.994.1 Vendor ID of the near-end xTU. 
    Vendor ID according to chapters 7.4.1/2 of G997.1 and 7.13.1.1/2 of G.997.2. 
*/
typedef struct
{
   /** Number of bytes to be read starting from the "Offset" provided in the
   message header.
   */
   T_HMH_ParaU16 NumRead;
} T_HMH_CmdVendorIdNeGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_VENDOR_ID_NE_GET_ ACK_Vendor_ID_NE_Get
 *  @{
 */

/** Message ID for ACK_Vendor_ID_NE_Get.  */
#define HMH_ACK_VENDOR_ID_NE_GET 0x0340u

/** Provides the G.994.1 Vendor ID of the near-end xTU. */
typedef struct
{
   /** G.994.1 Vendor ID.
   Vendor ID according to chapters 7.4.1/2 of G997.1 and 7.13.1.1/2 of G.997.2. 

   The last word contains the FW version number in the short form (see
   ACK_Version_Info_Get).

   @note
   Byte Sequence: For all inventory status messages, the first octet of
   the eoc command parameter (received over the line first) is contained in
   bits 7:0 of the message, the second one in bits 15:8. \n
   Example: In ACK_Vendor_ID_NE_Get the first word, bits 7:0 contain the high byte
   of the T.35 country code (16 bit parameter), bits 15:8 contain the low byte of it.
   */
   T_HMH_ParaU16 VendorId[4];
} T_HMH_AckVendorIdNeGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SYS_VENDOR_ID_NE_GET_ CMD_Sys_Vendor_ID_NE_Get
 *  @{
 */

/** Message ID for CMD_Sys_Vendor_ID_NE_Get.  */
#define HMH_CMD_SYS_VENDOR_ID_NE_GET 0x0338u

/** Message properties for CMD_Sys_Vendor_ID_NE_Get.  */
#define HMH_CMD_SYS_VENDOR_ID_NE_GET_EXTEND (HMH_CMD_SYS_VENDOR_ID_NE_GET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Requests the System Vendor ID of the near-end xTU.
 */
typedef struct
{
   /** Number of Bytes to be Read.
   - Fixed Value: 8D
   */
   T_HMH_ParaU16 NumRead;
} T_HMH_CmdSysVendorIdNeGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SYS_VENDOR_ID_NE_GET_ ACK_Sys_Vendor_ID_NE_Get
 *  @{
 */

/** Message ID for ACK_Sys_Vendor_ID_NE_Get.  */
#define HMH_ACK_SYS_VENDOR_ID_NE_GET 0x0338u

/** Delivers the System Vendor ID of the near-end xTU. */
typedef struct
{
   /** System Vendor ID.
   System Vendor ID according to sections 7.4.3/4 of G997.1 and 7.13.2.1/2 of G.997.2.
   The byte order is as described in @ref _MSG_ACK_VENDOR_ID_NE_GET_.
   */
   T_HMH_ParaU16 SysVendorId[4];
} T_HMH_AckSysVendorIdNeGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SYS_VENDOR_VERSION_NUM_NE_GET_ CMD_Sys_Vendor_Version_Num_NE_Get
 *  @{
 */

/** Message ID for CMD_Sys_Vendor_Version_Num_NE_Get.  */
#define HMH_CMD_SYS_VENDOR_VERSION_NUM_NE_GET 0x033Au

/** Message properties for CMD_Sys_Vendor_Version_Num_NE_Get.  */
#define HMH_CMD_SYS_VENDOR_VERSION_NUM_NE_GET_EXTEND (HMH_CMD_SYS_VENDOR_VERSION_NUM_NE_GET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Requests the system vendor version number of the near-end xTU.
 */
typedef struct
{
   /** Number of bytes to be read.
   - Fixed Value: 16D
   */
   T_HMH_ParaU16 NumRead;
} T_HMH_CmdSysVendorVersionNumNeGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SYS_VENDOR_VERSION_NUM_NE_GET_ ACK_Sys_Vendor_Version_Num_NE_Get
 *  @{
 */

/** Message ID for ACK_Sys_Vendor_Version_Num_NE_Get.  */
#define HMH_ACK_SYS_VENDOR_VERSION_NUM_NE_GET 0x033Au

/** Reports the system vendor version number of the near-end xTU. */
typedef struct
{
   /** System Vendor Version Number.
   (Sections 7.4.5/6 of G997.1 and 7.13.1.3/4 of G.997.2.) \n
   The byte order is as described in @ref _MSG_ACK_VENDOR_ID_NE_GET_.
   */
   T_HMH_ParaU16 VersionNum[8];
} T_HMH_AckSysVendorVersionNumNeGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SYS_VENDOR_SERIAL_NUM_NE_GET_ CMD_Sys_Vendor_Serial_Num_NE_Get
 *  @{
 */

/** Message ID for CMD_Sys_Vendor_Serial_Num_NE_Get.  */
#define HMH_CMD_SYS_VENDOR_SERIAL_NUM_NE_GET 0x0339u

/** Message properties for CMD_Sys_Vendor_Serial_Num_NE_Get.  */
#define HMH_CMD_SYS_VENDOR_SERIAL_NUM_NE_GET_EXTEND (HMH_CMD_SYS_VENDOR_SERIAL_NUM_NE_GET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Requests the system vendor serial number of the near-end xTU. */
typedef struct
{
   /** Number of Bytes to be Read.
   - Fixed Value: 32D
   */
   T_HMH_ParaU16 NumRead;
} T_HMH_CmdSysVendorSerialNumNeGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SYS_VENDOR_SERIAL_NUM_NE_GET_ ACK_Sys_Vendor_Serial_Num_NE_Get
 *  @{
 */

/** Message ID for ACK_Sys_Vendor_Serial_Num_NE_Get.  */
#define HMH_ACK_SYS_VENDOR_SERIAL_NUM_NE_GET 0x0339u

/** Reports the system vendor serial number of the near-end xTU. */
typedef struct
{
   /** System Vendor Serial Number.
  (Sections 7.4.7/8 of G997.1 and 7.13.2.3/4 of G.997.2.) \n
  The byte order is as described in @ref _MSG_ACK_VENDOR_ID_NE_GET_.
   */
   T_HMH_ParaU16 SerialNum[16];
} T_HMH_AckSysVendorSerialNumNeGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_AUX_INVENTORY_INFO_NE_GET_ CMD_Aux_Inventory_Info_NE_Get
 *  @{
 */

/** Message ID for CMD_Aux_Inventory_Info_NE_Get.  */
#define HMH_CMD_AUX_INVENTORY_INFO_NE_GET 0x0342u

/** Message properties for CMD_Aux_Inventory_Info_NE_Get.  */
#define HMH_CMD_AUX_INVENTORY_INFO_NE_GET_EXTEND (HMH_CMD_AUX_INVENTORY_INFO_NE_GET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Requests auxiliary inventory information of the near-end xTU. */
typedef struct
{
   /** Number of Bytes to be Read.
    - Min. Value: 2D
    - Max. Value: 64D
   */
   T_HMH_ParaU16 NumRead;
} T_HMH_CmdAuxInventoryInfoNeGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AUX_INVENTORY_INFO_NE_GET_ ACK_Aux_Inventory_Info_NE_Get
 *  @{
 */

/** Message ID for ACK_Aux_Inventory_Info_NE_Get.  */
#define HMH_ACK_AUX_INVENTORY_INFO_NE_GET 0x0342u

/** Delivers auxiliary inventory information of the near-end xTU. */
typedef struct
{
   /** Auxiliary Inventory Information.
   Up to 64 octets of auxiliary inventory information according to chapters 11.2.3.6
   of G.993.2 and 11.2.2.10 of G.9701.)
   */
   T_HMH_ParaU16 AuxInfo[32];
} T_HMH_AckAuxInventoryInfoNeGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_VN_BREAKPOINTS_TX_SET_ CMD_VN_Breakpoints_Tx_Set
 *  @{
 */

/** Message ID for CMD_VN_Breakpoints_Tx_Set.  */
#define HMH_CMD_VN_BREAKPOINTS_TX_SET 0x882Fu

/** Message properties for CMD_VN_Breakpoints_Tx_Set.  */
#define HMH_CMD_VN_BREAKPOINTS_TX_SET_EXTEND (HMH_CMD_VN_BREAKPOINTS_TX_SET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures the virtual noise PSD for the transmit direction via breakpoints
   obtained from G.997.1. The CPE receiver uses this to adjust the SNR
   computation for the expected noise levels.

   @note
   In case of multi-mode operation, breakpoints for the passband edge frequencies
   have to be configured by the higher layer SW for each enabled operation mode
   in one common breakpoint array (no selector!). If e.g. the operation modes
   ADSL2 Annex A, L, M and ADSL2+  Annex M are included in the multi-mode operation,
   breakpoints with tone indices = 32, 59, 128, 256, 511 have to be programmed.
   If some of the required breakpoints are not delivered by the management layer
   the higher layer SW has to execute an interpolation as described in 8.5.1.1.2/G.992.3
   for the required breakpoints. After the end of the handshake procedure, the
   selected operation mode is known and only the corresponding passband breakpoints
   will be communicated to xTU-R.
   */
typedef struct
{
    /** Number of Breakpoints.
       Number of breakpoints for transmit PSD
       - Min. Value: 1D
       - Max. Value: 32D (VDSL)
       - Max. Value: 16D (ADSL2/2+) ; (According to G.997, chapter 7.3.1.7.3 (15) + Nyquist Index(1))
       - Default Value: 5D
    */
   T_HMH_ParaU16 NumBrkpts;
   /** Breakpoint Descriptor TxREFVNds.
   Breakpoint Descriptor for Downstream Transmit virtual noise PSD. The
   definition consists of the tone index and PSD level of the tone. The CPE uses
   this virtual noise PSD information for calculating the BAT.
   The range is -140 dBm/Hz to -40 dBm/Hz coded in 0.5 dB steps.
   Coding rule for the virtual noise PSD level is: \n
   TxREFVNds[dBm/Hz]= -0.5*level[dB] resulting in the following range for "level":
   - Min. Value: 80D
   - Max. Value: 280D
   - Special Value: 281D ; indicates a PSD level of 0 W/Hz.
   - Default Values (Tone index, PSD level): (32,281), (59,281), (128,281), (256,281), (511,281).

   @note
   -# TXREFVNds=-40 dBm/Hz corresponds to level=80.
   -# TXREFVNds=-140 dBm/Hz corresponds to level=280.
   -# The FW internally interpretes a range from 281 to 335 as 0 W/Hz, but the host
     shall use only one special value, the 281.
  */
   T_HMH_VnxPsdBreak Breakpoint[32];
} T_HMH_CmdVnBreakpointsTxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_VN_BREAKPOINTS_TX_SET_ ACK_VN_Breakpoints_Tx_Set
 *  @{
 */

/** Message ID for ACK_VN_Breakpoints_Tx_Set.  */
#define HMH_ACK_VN_BREAKPOINTS_TX_SET 0x882Fu

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_VN_BREAKPOINTS_RX_SET_ CMD_VN_Breakpoints_Rx_Set
 *  @{
 */

/** Message ID for CMD_VN_Breakpoints_Rx_Set.  */
#define HMH_CMD_VN_BREAKPOINTS_RX_SET 0x8830u

/** Message properties for CMD_VN_Breakpoints_Rx_Set.  */
#define HMH_CMD_VN_BREAKPOINTS_RX_SET_EXTEND (HMH_CMD_VN_BREAKPOINTS_RX_SET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures the virtual noise PSD in receive direction via breakpoints. This
   information is used by the CO receiver for adjusting the SNR computation
   during training. */
typedef struct
{
    /** Number of Breakpoints.
       Number of breakpoints for transmit PSD
       - Min. Value: 1D
       - Max. Value: 16D

    @note
    G.997 defines the maximum number of breakpoints as 16 for VDSL2 and 4 for ADSL2/2+,
    Vinax V3 supports 16 even in ADSL2/2+.

    */
   T_HMH_ParaU16 NumBrkpts;
   /** Breakpoint Descriptor VNus.
   Breakpoint Descriptor for upstream virtual noise PSD, used for either
   TxRef or RxRef virtual noise, depending on which is enabled with
   @ref _MSG_CMD_OPERATION_OPTIONS_SET_ . The definition consists of the tone
   index and PSD level of the tone. Values for the PSD level are coded in 0.5 dB steps.
   The CPE uses this virtual noise PSD information for calculating the BAT.
   The range is -140 dBm/Hz to -40 dBm/Hz coded in 0.5 dB steps.
   Coding rule for the virtual noise PSD level is: \n
   VNus[dBm/Hz]= -0.5*level[dB] resulting in the following range for "level":
   - Min. Value: 80D
   - Max. Value: 280D
   - Special Value: 281D; indicates a PSD level of 0 W/Hz.

   @note
   Notes: Examples
   VNus=-40 dBm/Hz corresponds to level=80.
   VNus=-140 dBm/Hz corresponds to level=280.
   The FW internally interpretes a range from 281 to 335 as 0 W/Hz, but the host
   shall use only one special value, the 281.
   */
   T_HMH_VnxPsdBreak Breakpoint[16];
} T_HMH_CmdVnBreakpointsRxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_VN_BREAKPOINTS_RX_SET_ ACK_VN_Breakpoints_Rx_Set
 *  @{
 */

/** Message ID for ACK_VN_Breakpoints_Rx_Set.  */
#define HMH_ACK_VN_BREAKPOINTS_RX_SET 0x8830u

/** @} */




/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_OLR_CONTROL_ CMD_OLR_Control
 *  @{
 */

/** Message ID for CMD_OLR_Control.  */
#define HMH_CMD_OLR_CONTROL 0x850Fu

/** Message properties for CMD_OLR_Control.  */
#define HMH_CMD_OLR_CONTROL_EXTEND (HMH_CMD_OLR_CONTROL | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)


/** OlrControl0: ROC TX (VDSL only).
    Enables/Disables the robust overhead channel (ROC) for SOS in downstream
    direction.
    - Default Value: @ref VNX_DISABLE

    @note
    Not supported yet.
*/
#define HMH_850F_ROC_TX_MASK 0x1000u
/** Bit offset of HMH_850F_ROC_TX_MASK.  */
#define HMH_850F_ROC_TX_POS 12
/** OlrControl0: ROC RX (VDSL only).
    Enables/Disables the robust overhead channel (ROC) for SOS in upstream
    direction.
    - Default Value: @ref VNX_DISABLE

    @note
    Not supported yet.
*/
#define HMH_850F_ROC_RX_MASK 0x0800u
/** Bit offset of HMH_850F_ROC_RX_MASK.  */
#define HMH_850F_ROC_RX_POS 11
/** OlrControl0: SOS TX (VDSL only).
    Enables/Disables SOS in transmit direction. Each side can initiate an SOS
    for its receive side only (CO for RX, CPE for TX).
    If disabled at the CO as receiver of TX SOS requests, it rejects all
    such requests.
    - Default Value: @ref VNX_DISABLE

    @note
    Not supported yet.
*/
#define HMH_850F_SOS_TX_MASK 0x0400u
/** Bit offset of HMH_850F_SOS_TX_MASK.  */
#define HMH_850F_SOS_TX_POS 10
/** OlrControl0: SOS RX (VDSL only).
    Enables/Disables SOS in receive direction. Each side can initiate an SOS for
    its receive side only (CO for RX). If enabled at the CO, the FW sends an
    upstream SOS request to the CPE if the condition is met.
    - Default Value: @ref VNX_DISABLE

    @note
    Not supported yet.
*/
#define HMH_850F_SOS_RX_MASK 0x0200u
/** Bit offset of HMH_850F_SOS_RX_MASK.  */
#define HMH_850F_SOS_RX_POS 9
/** OlrControl0: SRA TX Option2: Change of Tp, Gp, Bp (VDSL only).
    Enables/Disables support for changing the overhead channel relevant framing
    parameters Tp, Gp, Bp for downstream SRA.
    If it is actually used depends also on the CPE capability to support it.
    - Default Value: @ref VNX_DISABLE

    @note
    Support is indicated during initialization in O-MSG 1 and R-MSG 2 with
    the OLR capabilities (part of the PMS-TC capabilities).
*/
#define HMH_850F_SRA_TX_OPT2_TGB_MASK  0x0100u
/** Bit offset of HMH_850F_SRA_TX_OPT2_TGB_MASK.  */
#define HMH_850F_SRA_TX_OPT2_TGB_POS  8
/** OlrControl0: SRA TX Option1: DCID (VDSL only).
    Enables/Disables support for dynamic change of interleaver depth (DCID) for downstream SRA.
    If it is actually used depends also on the CPE capability to support it.
    - Default Value: @ref VNX_DISABLE

    @note
    Support is indicated during initialization in O-MSG 1 and R-MSG 2 with the
    OLR capabilities (part of the PMS-TC capabilities).
*/
#define HMH_850F_SRA_TX_OPT1_DCID_MASK 0x0080u
/** Bit offset of HMH_850F_SRA_TX_OPT1_DCID_MASK.  */
#define HMH_850F_SRA_TX_OPT1_DCID_POS 7
/** OlrControl0: SRA RX Option2: Change of Tp, Gp, Bp (VDSL only).
    Enables/Disables support for changing the overhead channel relevant framing
    parameters Tp, Gp, Bp for upstream SRA.
    If it is actually used depends also on the CPE capability to support it.
    - Default Value: @ref VNX_DISABLE

    @note
    Support is indicated during initialization in O-MSG 1 and R-MSG 2 with the
    OLR capabilities (part of the PMS-TC capabilities).
    - Tp: Number of MDFs in an overhead subframe
    - Gp: Total number of overhead octets in an OH subframe
    - Bp: Number of payload bytes from a bearer channel per mux data frame

*/
#define HMH_850F_SRA_RX_OPT2_TGB_MASK  0x0040u
/** Bit offset of HMH_850F_SRA_RX_OPT2_TGB_MASK.  */
#define HMH_850F_SRA_RX_OPT2_TGB_POS  6

/** OlrControl0: SRA RX Option1: DCID (VDSL only).
    Enables/Disables support for dynamic change of interleaver depth (DCID) for
    SRA in receive direction.
    If it is actually used depends also on the far-end capability to support it.
    - Default Value: @ref VNX_DISABLE

    @note
    Support is indicated during initialization in O-MSG 1 and R-MSG 2 with the
    OLR capabilities (part of the PMS-TC capabilities).
*/
#define HMH_850F_SRA_RX_OPT1_DCID_MASK 0x0020u
/** Bit offset of HMH_850F_SRA_RX_OPT1_DCID_MASK.  */
#define HMH_850F_SRA_RX_OPT1_DCID_POS 5

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
/** OlrControl0: Auto-SRA TX.
    Enables/Disables autonomous SRA in transmit direction. Each side can
    initiate SRA for its receive side only (CO for US, CPE for DS).
    If disabled, all received SRA requests will be rejected.
    - Default (ADSL-CPE): @ref VNX_DISABLE
    - Default (ADSL-CO): @ref VNX_ENABLE
    - Default (VDSL): @ref VNX_ENABLE
*/
#define HMH_850F_AUTO_SRA_TX_MASK 0x0008u
/** Bit offset of HMH_850F_AUTO_SRA_TX_MASK.  */
#define HMH_850F_AUTO_SRA_TX_POS 3
/** OlrControl0: Auto-SRA RX.
    Enables/Disables autonomous SRA in receive direction. If enabled,
    the FW sends an SRA request if the condition is met.
    - Default (ADSL-CPE): @ref VNX_DISABLE
    - Default (ADSL-CO): @ref VNX_ENABLE
    - Default (VDSL): @ref VNX_ENABLE

    @note
    Not for ADSL1.
*/
#define HMH_850F_AUTO_SRA_RX_MASK 0x0004u
/** Bit offset of HMH_850F_AUTO_SRA_RX_MASK.  */
#define HMH_850F_AUTO_SRA_RX_POS 2
/** OlrControl0: TX Bit Swaps.
    Enables/Disables bitswaps  in transmit direction.
    - Default Value: @ref VNX_ENABLE

    @note
    Not for ADSL1.
*/
#define HMH_850F_BS_TX_MASK 0x0002u
/** Bit offset of HMH_850F_BS_TX_MASK. */
#define HMH_850F_BS_TX_POS 1
/** OlrControl0: RX Bit Swaps.
    Enables/Disables bitswaps  in receive direction.
    Default Value: @ref VNX_ENABLE
*/
#define HMH_850F_BS_RX_MASK 0x0001u
/** Bit offset of HMH_850F_BS_RX_MASK. */
#define HMH_850F_BS_RX_POS 0

/** Enables/Disables support for certain OLR types in VDSL/ADSL (Bitswap, SRA, SOS).
    For G.FAST @ref _MSG_CMD_FAST_OLR_CONTROL_ has to be used.

    An OLR transition is always initiated by the receiving PMD, so the CO
    requests the OLR event for upstream and CPE for downstream direction.

    @note
    -# "TX" and "RX" refer to transmit and receive direction of the data and NOT
        to the direction each side transmits/receives OLR requests for. For
        instance, at the CPE "Tx" refers to bitswap for US. US bitswap requests
        are initiated by the CO, so if "TX" is disabled at the CPE, the CPE would
        reject any received US bitswap request.
    -# The message is applicable in any state, nevertheless many settings
       will become effective fully only after transferring the modified values
       to the CPE during the next reinitialization.
*/
typedef struct
{
    /** Selector. */
    T_HMH_CmdOlrControlSel  Selector;
    /** Reserved (padding)*/
    T_HMH_ParaU16 Res;
    /** Bitmap OlrControl0.
    Configuration values.(See definitions starting from @ref HMH_850F_ROC_TX_MASK.)

    @note
    In ADSL1 (G.992.1) Bitswaps (RX and TX) are the only applicable option.

    */
    T_HMH_ParaU16 OlrControl0;
    } T_HMH_CmdOlrControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_OLR_CONTROL_ ACK_OLR_Control
 *  @{
 */

/** Message ID for ACK_OLR_Control.  */
#define HMH_ACK_OLR_CONTROL 0x850Fu

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_FAST_OLR_CONTROL_ CMD_FAST_OLR_Control
 *  @{
 */

/** Message ID for CMD_FAST_OLR_Control.  */
#define HMH_CMD_FAST_OLR_CONTROL 0x8F0Fu

/** Message properties for CMD_FAST_OLR_Control.  */
#define HMH_CMD_FAST_OLR_CONTROL_EXTEND (HMH_CMD_FAST_OLR_CONTROL | PROP_FAST | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** OlrControl: TIGA TX.
    Transmitter initiated gain adjustment (TIGA) in (data) transmit direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_TIGA_TX_MASK 0x0800u
/** OlrControl: Bit offset of HMH_8F0F_TIGA_TX_MASK. */
#define HMH_8F0F_TIGA_TX_POS 11

/** OlrControl: TIGA RX.
    Transmitter initiated gain adjustment (TIGA) in (data) receive direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_TIGA_RX_MASK 0x0400u
/** OlrControl: Bit offset of HMH_8F0F_TIGA_RX_MASK. */
#define HMH_8F0F_TIGA_RX_POS 10

/** OlrControl: RPA TX.
    RMC parameter adjustment (RPA) in transmit direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_RPA_TX_MASK 0x0200u
/** OlrControl: Bit offset of HMH_8F0F_RPA_TX_MASK. */
#define HMH_8F0F_RPA_TX_POS 9
/** OlrControl: RPA RX.
    RMC parameter adjustment (RPA) in receive direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_RPA_RX_MASK 0x0100u
/** OlrControl: Bit offset of HMH_8F0F_RPA_RX_MASK. */
#define HMH_8F0F_RPA_RX_POS 8

/** OlrControl: FRA DOI TX.
    Fast Rate Adaptation (FRA) for Discontinuous Operation Interval (DOI) in transmit direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_FRA_DOI_TX_MASK 0x0080u
/** OlrControl: Bit offset of HMH_8F0F_FRA_DOI_TX_MASK. */
#define HMH_8F0F_FRA_DOI_TX_POS 7
/** OlrControl: FRA DOI RX.
    Fast Rate Adaptation (FRA) for Discontinuous Operation Interval (DOI) in receive direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_FRA_DOI_RX_MASK 0x0040u
/** OlrControl: Bit offset of HMH_8F0F_FRA_DOI_RX_MASK. */
#define HMH_8F0F_FRA_DOI_RX_POS 6

/** OlrControl: FRA NOI TX.
    Fast Rate Adaptation (FRA) for Normal Operation Interval (NOI) in transmit direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_FRA_NOI_TX_MASK 0x0020u
/** OlrControl: Bit offset of HMH_8F0F_FRA_NOI_TX_MASK. */
#define HMH_8F0F_FRA_NOI_TX_POS 5
/** OlrControl: FRA NOI RX.
    Fast Rate Adaptation (FRA) for Normal Operation Interval (NOI) in receive direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_FRA_NOI_RX_MASK 0x0010u
/** OlrControl: Bit offset of HMH_8F0F_FRA_NOI_RX_MASK. */
#define HMH_8F0F_FRA_NOI_RX_POS 4
/** OlrControl: TX SRA.
    SRA in (data) transmit direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_SRA_TX_MASK 0x0008u
/** OlrControl: Bit offset of HMH_8F0F_SRA_TX_MASK. */
#define HMH_8F0F_SRA_TX_POS 3
/** OlrControl: RX SRA.
    SRA in (data) receive direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_SRA_RX_MASK 0x0004u
/** OlrControl: Bit offset of HMH_8F0F_SRA_RX_MASK. */
#define HMH_8F0F_SRA_RX_POS 2
/** OlrControl: TX Bitswaps.
    Bitswaps in (data) transmit direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_BS_TX_MASK 0x0002u
/** OlrControl: Bit offset of HMH_8F0F_BS_TX_MASK.*/
#define HMH_8F0F_BS_TX_POS 1
/** OlrControl: RX Bitswaps.
    Bitswaps in (data) receive direction.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8F0F_BS_RX_MASK 0x0001u
/** OlrControl: Bit offset of HMH_8F0F_BS_RX_MASK.*/
#define HMH_8F0F_BS_RX_POS 0


/** Enables/Disables OLR types in G.FAST (Bitswap, SRA, RPA, FRA, TIGA). 

    For VDSL/ADSL @ref _MSG_CMD_OLR_CONTROL_ has to be used.

    @note
    -# "TX" and "RX" refer to transmit and receive direction of the data and NOT
        to the direction each side transmits/receives OLR requests for. For
        instance, at the CPE "Tx" refers to bitswap for US. US bitswap requests
        are initiated by the CO, so if "TX" is disabled at the CPE, the CPE would
        reject any received US bitswap request.
    -# The message is applicable in any state, nevertheless many settings
       will become effective fully only after transferring the modified values
       to the CPE during the next reinitialization.
*/
typedef struct
{
    /** Bitmap OlrControl.
    Configuration values.(See definitions starting from @ref HMH_OLR_TIGA_TX_MASK.)
    */
    T_HMH_ParaU16 OlrControl;
} T_HMH_CmdFastOlrControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_FAST_OLR_CONTROL_ ACK_FAST_OLR_Control
 *  @{
 */

/** Message ID for ACK_FAST_OLR_Control.  */
#define HMH_ACK_FAST_OLR_CONTROL 0x8F0Fu

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SRA_TX_CONFIGURE_ CMD_SRA_Tx_Configure
 *  @{
 */

/** Message ID for CMD_SRA_Tx_Configure.  */
#define HMH_CMD_SRA_TX_CONFIGURE 0x8845u

/** Message properties for CMD_SRA_Tx_Configure.  */
#define HMH_CMD_SRA_TX_CONFIGURE_EXTEND (HMH_CMD_SRA_TX_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures the SRA behaviour in transmit direction.
    @note
    Since configured only at the CO side, the listed ranges and default values of all
    parameters refer to downstream as transmit direction.
*/
typedef struct
{
    /** Selector.  */
    T_HMH_CmdSraConfigureSel Selector;
    /** Reserved (padding)*/
    T_HMH_ParaU16 Res;
    /** Configuration values. */
    T_HMH_CmdSraConfigureSingle tCmdSraTxConfigureSingle;
} T_HMH_CmdSraTxConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SRA_TX_CONFIGURE_ ACK_SRA_Tx_Configure
 *  @{
 */

/** Message ID for ACK_SRA_Tx_Configure.  */
#define HMH_ACK_SRA_TX_CONFIGURE 0x8845u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SRA_RX_CONFIGURE_ CMD_SRA_Rx_Configure
 *  @{
 */

/** Message ID for CMD_SRA_Rx_Configure.  */
#define HMH_CMD_SRA_RX_CONFIGURE 0x8846u

/** Message properties for CMD_SRA_Rx_Configure.  */
#define HMH_CMD_SRA_RX_CONFIGURE_EXTEND (HMH_CMD_SRA_RX_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures the SRA behaviour in receive direction.
    @note
    Since configured only at the CO side, the listed ranges and default values of all
    parameters refer to upstream as receive direction.
*/
typedef struct
{
    /** Selector.  */
    T_HMH_CmdSraConfigureSel Selector;
    /** Reserved (padding)*/
    T_HMH_ParaU16 Res;
    /** Configuration values. */
    T_HMH_CmdSraConfigureSingle tCmdSraRxConfigureSingle;
} T_HMH_CmdSraRxConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SRA_RX_CONFIGURE_ ACK_SRA_Rx_Configure
 *  @{
 */

/** Message ID for ACK_SRA_Rx_Configure.  */
#define HMH_ACK_SRA_RX_CONFIGURE 0x8846u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_FRA_TX_CONFIGURE_ CMD_FRA_Tx_Configure
 *  @{
 */

/** Message ID for CMD_FRA_Tx_Configure.  */
#define HMH_CMD_FRA_TX_CONFIGURE 0x8F0Du

/** Message properties for CMD_FRA_Tx_Configure.  */
#define HMH_CMD_FRA_TX_CONFIGURE_EXTEND (HMH_CMD_FRA_TX_CONFIGURE | PROP_FAST | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures the FRA behaviour in transmit direction.
    @note
    Since configured only at the CO side, the listed ranges and default values of all
    parameters refer to downstream as transmit direction.
*/
typedef struct
{
    /** FRA Configuration Structure for Tx Direction.

    @note
    Since configured only at the CO side, the listed ranges and default values of
    all parameters refer to downstream as transmit direction.
    */
    T_HMH_FraConfig    tFraConfigTx;
} T_HMH_CmdFraTxConfigure;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_FRA_TX_CONFIGURE_ ACK_FRA_Tx_Configure
 *  @{
 */

/** Message ID for ACK_FRA_Tx_Configure.  */
#define HMH_ACK_FRA_TX_CONFIGURE 0x8F0Du

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_FRA_RX_CONFIGURE_ CMD_FRA_Rx_Configure
 *  @{
 */

/** Message ID for CMD_FRA_Rx_Configure.  */
#define HMH_CMD_FRA_RX_CONFIGURE 0x8F0Eu

/** Message properties for CMD_FRA_Rx_Configure.  */
#define HMH_CMD_FRA_RX_CONFIGURE_EXTEND (HMH_CMD_FRA_RX_CONFIGURE | PROP_FAST | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures the FRA behaviour in receive direction. */
typedef struct
{
    /** FRA Configuration Structure for Rx Direction.

    @note
    Since configured only at the CO side, the listed ranges and default values of
    all parameters refer to upstream as receive direction.
    */
    T_HMH_FraConfig    tFraConfigRx;
} T_HMH_CmdFraRxConfigure;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_FRA_RX_CONFIGURE_ ACK_FRA_Rx_Configure
 *  @{
 */

/** Message ID for ACK_FRA_Rx_Configure.  */
#define HMH_ACK_FRA_RX_CONFIGURE 0x8F0Eu

/** @} */




/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SOS_TX_CONFIGURE_ CMD_SOS_Tx_Configure
 *  @{
 */

/** Message ID for CMD_SOS_Tx_Configure.  */
#define HMH_CMD_SOS_TX_CONFIGURE 0x8847u

/** Message properties for CMD_SOS_Tx_Configure.  */
#define HMH_CMD_SOS_TX_CONFIGURE_EXTEND (HMH_CMD_SOS_TX_CONFIGURE | PROP_VDSL | PROP_V3_X | PROP_IDLE)

/** The messages configures SOS triggering parameters for the transmit direction.
    They are configured at the VTU-O and transferred to the VTU-R during
    initialization with O-MSG1.
    @note
    Since configured only at the CO side, the listed ranges and default values of all
    parameters refer to downstream as transmit direction.
*/
typedef struct
{
    /** SOS-TIME Window Tx.
    (Section 7.3.1.10.1 of G.997.1)
    A non-zero value indicates that the standard SOS triggering criteria are
    enabled. In this case, SOS-TIME is the duration of the time window used in
    the standard SOS triggering criteria. This time window is applied to
    sequential time steps.
    The valid range of non-zero values is from 64 ms to 16320 ms in steps of
    64ms.
    Coding rule for the value to be inserted here is:  value= 1/64 * SOS_TIME
    [ms]
    - Min. Value: 1D
    - Max. Value: 255D
    - Default Value: 16D
    - Special Value: 0D, indicating that the standard SOS triggering criteria are
    disabled. i.e. vendor discretionary values may be used instead.

    @note
    The default value 16 corresponds to 16* 64ms=1024 ms.
    */
    T_HMH_ParaU16 SosTime;
    /** SOS-NTONES for Tx.
    (Section 7.3.1.10.3 of G.997.1)
    The integer minimum percentage of tones in the downstream MEDLEY SET that
    must be degraded in order to fulfil the first sub-condition of the standard
    SOS triggering criteria.
    - Min. Value: 1D
    - Max. Value: 100D
    - Default Value: 10D
    */
    T_HMH_ParaU16 SosNtones;
    /** SOS-CRC for Tx.
    (Section 7.3.1.10.5 of G.997.1)
    Downstream minimum number of normalized CRC anomalies (SOS-CRCds) received in
    SOS-TIMEds seconds. (This is the second sub-condition of the standard SOS
    triggering criteria.)
    - Resolution: 0.02
    - Range: 0.02 to ((2^16)-1)*0.02
    Coding rule for the value to be inserted here is:  value= SOS-CRCds / 0.02
    - Min. Value: 1D
    - Max. Value: 65535D
    - Default Value: 5000D

    @note
    The default value 5000 corresponds to a SOS-CRCds of 0.02*5000 = 100.
    */
    T_HMH_ParaU16 SosCrc;
    /** MAX-SOS for Tx.
    Downstream maximum number of SOS events performed.(Section 7.3.1.10.7 of
    G.997.1)
    If the number of successful SOS procedures in the downstream direction
    performed within a 120-second interval exceeds MAX-SOS-ds, the modem goes to
    FAIL state.
    The 120-second measurement interval starts at the first successful SOS
    procedure after getting into Showtime and restarts at the first successful
    SOS procedure occurring after a previous 120-second period interval has
    expired with the number of successful SOS procedures being less than MAX-SOS.
    - Min. Value: 1D
    - Max. Value: 15D
    - Default Value: 8D
    - Special Value: 0D ; indicating the maximum SOS number is unlimited.
    */
    T_HMH_ParaU16 MaxSos;
    /** SNRMOFFSET-ROC for Tx.
    Downstream SNR margin offset of ROC (Section 7.3.1.10.9 of G.997.1).
    The target noise margin for the ROC is then obtained by adding the offset to
    TARSNRM: TARSNRM_ROC=TARSNRM+SNRMOFFSET_ROC).
    - Resolution: 0.1 dB
    - Range: 0 to 31 dB
    - Default: 6 dB
    Coding rule for the value to be inserted here is:  value= 10*SNRMOFFSET_ROC
    [dB]
    - Min. Value: 0D
    - Max. Value: 310D
    - Default Value: 60D
    */
    T_HMH_ParaU16 SnrmoffsetRoc;
    /** INPMIN-ROC for Tx.
    Downstream minimum INP of ROC (Section 7.3.1.10.11 of G.997.1). The parameter
    is defined as the required INP_no_erasure value for the ROC.
    - Min. Value: 0D
    - Max. Value: 16D
    - Default Value: 0D

    @note
    A value of 0 means no impulse noise protection is required.
    */
    T_HMH_ParaU16 InpminRoc;
    /** Single-Step Size (G_SOS) for Tx.
    Downstream SOS single-step size as maximum number of tones that can be
    executed in a single step.
    Values:
    - @ref TONE_ALL (Default)
    - @ref TONE_256
    - @ref TONE_512
    - @ref TONE_1024
    */
    T_HMH_ParaU16 GSos;
} T_HMH_CmdSosTxConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SOS_TX_CONFIGURE_ ACK_SOS_Tx_Configure
 *  @{
 */

/** Message ID for ACK_SOS_Tx_Configure.  */
#define HMH_ACK_SOS_TX_CONFIGURE 0x8847u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SOS_RX_CONFIGURE_ CMD_SOS_Rx_Configure
 *  @{
 */

/** Message ID for CMD_SOS_Rx_Configure.  */
#define HMH_CMD_SOS_RX_CONFIGURE 0x8848u

/** Message properties for CMD_SOS_Rx_Configure.  */
#define HMH_CMD_SOS_RX_CONFIGURE_EXTEND (HMH_CMD_SOS_RX_CONFIGURE | PROP_VDSL | PROP_V3_X | PROP_IDLE)

/** The messages configures the upstream SOS triggering parameters. */


/** The messages configures SOS triggering parameters for the receive direction.
    @note
    Since configured only at the CO side, the listed ranges and default values of all
    parameters refer to upstream as receive direction.
*/
typedef struct
{
    /** SOS-TIME Window RX.
    (Section 7.3.1.10.2 of G.997.1)
    A non-zero value indicates that the standard SOS triggering criteria are
    enabled. In this case, SOS-TIME is the duration of the time window used in
    the standard SOS triggering criteria. This time window is applied to
    sequential time steps.
    The valid range of non-zero values is from 64 ms to 16320 ms in steps of
    64ms.
    Coding rule for the value to be inserted here is:  value= 1/64 * SOS_TIME
    [ms]
    - Min. Value: 1D
    - Max. Value: 255D
    - Default Value: 16D
    - Special Value: 0D; indicating that the standard SOS triggering criteria are
    disabled. i.e. vendor discretionary values may be used instead.

    @note
    The default value 16 corresponds to 16* 64ms=1024 ms.
    */
    T_HMH_ParaU16 SosTime;
    /** SOS-NTONES RX.
    (Section 7.3.1.10.4 of G.997.1)
    The integer minimum percentage of tones in the upstream MEDLEY SET that must
    be degraded in order to fulfil the first sub-condition of the standard SOS
    triggering criteria.
    - Min. Value: 1D
    - Max. Value: 100D
    - Default Value: 10D
    */
    T_HMH_ParaU16 SosNtones;
    /** SOS-CRC for RX.
    (Section 7.3.1.10.6 of G.997.1)
    Upstream minimum number of normalized CRC anomalies (SOS-CRCus) received in
    SOS-TIMEus seconds. (This is the second sub-condition of the standard SOS
    triggering criteria.)
    - Resolution: 0.02
    - Range: 0.02 to ((2^16)-1)*0.02
    Coding rule for the value to be inserted here is:  value= SOS-CRCus / 0.02
    - Min. Value: 1D
    - Max. Value: 65535D
    - Default Value: 5000D

    @note
    The default value 5000 corresponds to a SOS-CRCus of 0.02*5000 = 100.
    */
    T_HMH_ParaU16 SosCrc;
    /** MAX-SOS for RX.
    Upstream maximum number of SOS events performed.(Section 7.3.1.10.8 of
    G.997.1)
    If the number of successful SOS procedures in the upstream direction
    performed within a 120-second interval exceeds MAX-SOS-us, the modem goes to
    FAIL state.
    The 120-second measurement interval starts at the first successful SOS
    procedure after getting into Showtime and restarts at the first successful
    SOS procedure occurring after a previous 120-second period interval has
    expired with the number of successful SOS procedures being less than MAX-SOS.
    - Min. Value: 1D
    - Max. Value: 15D
    - Default Value: 8D
    - Special Value: 0D; indicating the maximum SOS number is unlimited.
    */
    T_HMH_ParaU16 MaxSos;
    /** SNRMOFFSET-ROC for RX.
    Upstream SNR margin offset of ROC (Section 7.3.1.10.10 of G.997.1).
    The target noise margin for the ROC is then obtained by adding the offset to
    TARSNRM: TARSNRM_ROC=TARSNRM+SNRMOFFSET_ROC).
    - Resolution: 0.1 dB
    - Range: 0 to 31 dB
    - Default : 6 dB
    Coding rule for the value to be inserted here is:  value= 10*SNRMOFFSET_ROC
    [dB]
    - Min. Value: 0D
    - Max. Value: 310D
    - Default Value: 60D
    */
    T_HMH_ParaU16 SnrmoffsetRoc;
    /** INPMIN-ROC for RX.
    Upstream minimum INP of ROC (Section 7.3.1.10.12 of G.997.1). The parameter
    is defined as the required INP_no_erasure value for the ROC.
    - Min. Value: 0D
    - Max. Value: 16D
    - Default Value: 0D

    @note
    A value of 0 means no impulse noise protection is required.
    */
    T_HMH_ParaU16 InpminRoc;
    /** Single-Step Size (G_SOS) for RX.
    Upstream SOS single-step size as maximum number of tones that can be executed
    in a single step.
    Values:
    - @ref TONE_ALL
    - @ref TONE_256
    - @ref TONE_512
    - @ref TONE_1024
    */
    T_HMH_ParaU16 GSos;
} T_HMH_CmdSosRxConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SOS_RX_CONFIGURE_ ACK_SOS_Rx_Configure
 *  @{
 */

/** Message ID for ACK_SOS_Rx_Configure.  */
#define HMH_ACK_SOS_RX_CONFIGURE 0x8848u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SOS_RATE_BC0_TX_SET_ CMD_SOS_Rate_BC0_Tx_Set
 *  @{
 */

/** Message ID for CMD_SOS_Rate_BC0_Tx_Set.  */
#define HMH_CMD_SOS_RATE_BC0_TX_SET 0x8849u

/** Message properties for CMD_SOS_Rate_BC0_Tx_Set.  */
#define HMH_CMD_SOS_RATE_BC0_TX_SET_EXTEND (HMH_CMD_SOS_RATE_BC0_TX_SET | PROP_VDSL | PROP_V3_X | PROP_IDLE)

/** The messages configures the SOS data rate for bearer channel 0 in transmit
    direction. (Section 7.3.2.1.6 of G.997.1).
    @note
    Since configured only at the CO side, the listed ranges and default values of all
    parameters refer to downstream as transmit direction.
*/
typedef struct
{
    /** PTM Minimum SOS Data Rate BC0 for TX.
    Minimum downstream SOS net data rate in multiples of 8kbit/s for bearer
    channel 0, PTM transmission (PTM MIN-SOS-BR-ds).
    - Default Value: 8D

    @note
    The default value 8 corresponds to 64kbit/s.
    */
    T_HMH_ParaU16 MinSosBr0Ptm;
    /** ATM Minimum SOS Data Rate BC0 for TX.
    Minimum downstream SOS net data rate in multiples of 8kbit/s for bearer
    channel 0, ATM transmission (ATM MIN-SOS-BR-ds).
    - Default Value: 8D

    @note
    The default value 8 corresponds to 64kbit/s.
    */
    T_HMH_ParaU16 MinSosBr0Atm;
} T_HMH_CmdSosRateBc0TxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SOS_RATE_BC0_TX_SET_ ACK_SOS_Rate_BC0_Tx_Set
 *  @{
 */

/** Message ID for ACK_SOS_Rate_BC0_Tx_Set.  */
#define HMH_ACK_SOS_RATE_BC0_TX_SET 0x8849u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SOS_RATE_BC0_RX_SET_ CMD_SOS_Rate_BC0_Rx_Set
 *  @{
 */

/** Message ID for CMD_SOS_Rate_BC0_Rx_Set.  */
#define HMH_CMD_SOS_RATE_BC0_RX_SET 0x884Bu

/** Message properties for CMD_SOS_Rate_BC0_Rx_Set.  */
#define HMH_CMD_SOS_RATE_BC0_RX_SET_EXTEND (HMH_CMD_SOS_RATE_BC0_RX_SET | PROP_VDSL | PROP_V3_X | PROP_IDLE)

/** The messages configures the SOS data rate for bearer channel 0 in receive direction.
   (Section 7.3.2.1.7 of G.997.1).
    @note
    Since configured only at the CO side, the listed ranges and default values of all
    parameters refer to upstream as receive direction.
*/
typedef struct
{
    /** PTM Minimum SOS Data Rate BC0 for RX.
    Minimum upstream SOS net data rate in multiples of 8kbit/s for bearer channel
    0, PTM transmission (PTM MIN-SOS-BR-us).
    - Default Value: 8D

    @note
    The default value 8 corresponds to 64 kbit/s.
    */
    T_HMH_ParaU16 MinSosBr0Ptm;
    /** ATM Minimum SOS Data Rate BC0 for RX.
    Minimum upstream SOS net data rate in multiples of 8kbit/s for bearer channel
    0, ATM transmission (ATM MIN-SOS-BR-us).
    - Default Value: 8D

    @note
    The default value 8 corresponds to 64kbit/s.
    */
    T_HMH_ParaU16 MinSosBr0Atm;
} T_HMH_CmdSosRateBc0RxSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SOS_RATE_BC0_RX_SET_ ACK_SOS_Rate_BC0_Rx_Set
 *  @{
 */

/** Message ID for ACK_SOS_Rate_BC0_Rx_Set.  */
#define HMH_ACK_SOS_RATE_BC0_RX_SET 0x884Bu

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_OLR_RX_EVENT_CONFIGURE_ CMD_OLR_Rx_Event_Configure
 *  @{
 */

/** Message ID for CMD_OLR_Rx_Event_Configure.*/
#define HMH_CMD_OLR_RX_EVENT_CONFIGURE 0x890Fu

/** Message properties for CMD_OLR_Rx_Event_Configure.*/
#define HMH_CMD_OLR_RX_EVENT_CONFIGURE_EXTEND (HMH_CMD_OLR_RX_EVENT_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)


/** Enables/Disables the generation of EVENT messages (EVT) for specific OLR events
   in receive direction. If the corresponding Enable bit for an OLR event is set, then the
   modem firmware will send an autonomous message @ref _MSG_EVT_OLR_RX_EVENT_GET_ if the OLR
   event happened in the last 1-second interval.
*/
typedef struct
{
   /** OlrEventEnable: Bitmap with specific RX OLR Events, description starting at
       @ref HMH_OLR_TIGA_OK_MASK. Each bit of this bitfield is to be configured as
       - 0: Disabled
       - 1: Enabled
       - Default Value: 0x01F3
   */
   T_HMH_OlrEvtVec OlrEventEnable;
} T_HMH_CmdOlrRxEventConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_OLR_RX_EVENT_CONFIGURE_ ACK_OLR_Rx_Event_Configure
 *  @{
 */

/** Message ID for ACK_OLR_Rx_Event_Configure.*/
#define HMH_ACK_OLR_RX_EVENT_CONFIGURE 0x890Fu

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_OLR_TX_EVENT_CONFIGURE_ CMD_OLR_Tx_Event_Configure
 *  @{
 */

/** Message ID for CMD_OLR_Tx_Event_Configure.*/
#define HMH_CMD_OLR_TX_EVENT_CONFIGURE 0x8910u

/** Message properties for CMD_OLR_Tx_Event_Configure.*/
#define HMH_CMD_OLR_TX_EVENT_CONFIGURE_EXTEND (HMH_CMD_OLR_TX_EVENT_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Enables/Disables the generation of EVENT messages (EVT) for specific OLR events
   in receive direction. If the corresponding Enable bit for an OLR event is set, then the
   modem firmware will send an autonomous message @ref _MSG_EVT_OLR_TX_EVENT_GET_ if the OLR
   event happened in the last 1-second interval.
*/
typedef struct
{
   /** OlrEventEnable: Bitmap with specific TX OLR Events, description starting at
       @ref HMH_OLR_TIGA_OK_MASK. Each bit of this bitfield is to be configured as
       - 0: Disabled
       - 1: Enabled
       - Default Value: 0x01F3
   */
   T_HMH_OlrEvtVec OlrEventEnable;
} T_HMH_CmdOlrTxEventConfigure;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_OLR_TX_EVENT_CONFIGURE_ ACK_OLR_Tx_Event_Configure
 *  @{
 */

/** Message ID for ACK_OLR_Tx_Event_Configure.*/
#define HMH_ACK_OLR_TX_EVENT_CONFIGURE 0x8910u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_MIB_CHECK_TX_CONFIGURE_ CMD_MIB_Check_Tx_Configure
 *  @{
 */

/** Message ID for CMD_MIB_Check_Tx_Configure. */
#define HMH_CMD_MIB_CHECK_TX_CONFIGURE 0x8842u

/** Message properties for CMD_MIB_Check_Tx_Configure. */
#define HMH_CMD_MIB_CHECK_TX_CONFIGURE_EXTEND (HMH_CMD_MIB_CHECK_TX_CONFIGURE | PROP_VDSL| PROP_ADSL | PROP_V3_X | PROP_IDLE)


/** Parameter0: Low Prio Training EVT.
    Enables the generation of autonomous MIB-check status messages (@ref _MSG_EVT_MIB_CHECK_STATUS_TX_GET_)
    for violated low priority MIB-checks during Training.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8842_MIBCHECK_LOWTR_EVT_ENA_MASK 0x0004
/** Bit offset of HMH_8842_MIBCHECK_LOWTR_EVT_ENA_MASK.  */
#define HMH_8842_MIBCHECK_LOWTR_EVT_ENA_POS 2

/** Parameter0: High Prio Training EVT.
    Enables the generation of autonomous MIB-check status messages (@ref _MSG_EVT_MIB_CHECK_STATUS_TX_GET_)
    for violated high priority MIB-checks during Training.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8842_MIBCHECK_HIGHTR_EVT_ENA_MASK 0x0002
/** Bit offset of HMH_8842_MIBCHECK_HIGHTR_EVT_ENA_MASK.  */
#define HMH_8842_MIBCHECK_HIGHTR_EVT_ENA_POS 1

/** Parameter0: High Prio Training Abort.
    Selects if Training shall be aborted if any high priority MIB-checks fails.
    The modem FSM then goes to FAIL state.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE

@note
For low priority training MIB-checks there is no Abort action. The only possible
action is to inform the host via MIB-check Event message.
*/
#define HMH_8842_MIBCHECK_HIGHTR_ABORT_MASK 0x0001
#define HMH_8842_MIBCHECK_HIGHTR_ABORT_POS 0


/** Configures optional MIB parameter checks for the transmit direction. \n
(Not for ADSL1!) */
typedef struct
{
   /** Training Options.
       Bitmap, description starting at @ref HMH_8842_MIBCHECK_LOWTR_EVT_ENA_MASK.
   */
   T_HMH_ParaU16 Parameter0;
   /** Reserved (padding) */
   T_HMH_ParaU16 Res;

   /** High priority Training checks.
      Bitmap classifying MIB-checks during Training as selecting high priority.
      Enabled means here "high priority" check, disabled means "low priority".
      See description starting at @ref HMH_MIBCHECK_SUPPSET_MASK and ending with
      @ref HMH_MIBCHECK_MP_DP_FOR_RP0_MASK.
      - Default Value: 0x00000000
   */
   T_HMH_ParaU32 MibCheckCfgTraining;

   /** MIB-Checks in Showtime.
      Bitmap selecting the MIB-checks to be done in Showtime. An OLR request
      is done only if all enabled checks are passed. See description starting
      at @ref HMH_MIBCHECK_SUPPSET_MASK and ending with @ref HMH_MIBCHECK_MINRATE_MASK.
      - Default Value: 0x00000000
   */
   T_HMH_ParaU32 MibCheckCfgShowtime;

   /** Event Configuration.
      It can be configured individually whether the violation info of a check
      shall be autonomously reported with @ref _MSG_EVT_MIB_CHECK_STATUS_TX_GET_ or not.
      It is independent from enabling/disabling the check in MibCheckCfgTraining
      and MibCheckCfgShowtime parameters.
      Bitmap, description starting at @ref HMH_MIBCHECK_SUPPSET_MASK
      and ending with @ref HMH_MIBCHECK_MP_DP_FOR_RP0_MASK.
      - Default Value: 0x00000000

      @note
      If disabled in MibCheckCfgShowtime, the OLR is done also in case of violation
      and the Event message is just informing about the violation.
   */
   T_HMH_ParaU32 EventConfig;
} T_HMH_CmdMibCheckTxConfigure;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_MIB_CHECK_TX_CONFIGURE_ ACK_MIB_Check_Tx_Configure
 *  @{
 */

/** Message ID for ACK_MIB_Check_Tx_Configure.  */
#define HMH_ACK_MIB_CHECK_TX_CONFIGURE 0x8842u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_MIB_CHECK_RX_CONFIGURE_ CMD_MIB_Check_Rx_Configure
 *  @{
 */

/** Message ID for CMD_MIB_Check_Rx_Configure. */
#define HMH_CMD_MIB_CHECK_RX_CONFIGURE 0x8843u

/** Message properties for CMD_MIB_Check_Rx_Configure. */
#define HMH_CMD_MIB_CHECK_RX_CONFIGURE_EXTEND (HMH_CMD_MIB_CHECK_RX_CONFIGURE | PROP_VDSL| PROP_ADSL | PROP_V3_X | PROP_IDLE)


/** Configures optional MIB parameter checks for the receive direction. \n
(Not for ADSL1!) */
typedef struct
{
   /** MIB-Checks in Showtime.
      Bitmap selecting the MIB-checks to be done in Showtime. An OLR request
      is done only if all enabled checks are passed. See description starting
      at @ref HMH_MIBCHECK_SUPPSET_MASK and ending with @ref HMH_MIBCHECK_MINRATE_MASK.
      - Default Value: 0x0000001C
   */
   T_HMH_ParaU32 MibCheckCfgShowtime;

   /** Event Configuration.
      It can be configured individually whether the violation info of a check
      shall be autonomously reported with @ref _MSG_EVT_MIB_CHECK_STATUS_RX_GET_ or not.
      It is independent from the enabling/disabling the check in MibCheckCfgShowtime.
      Bitmap, description starting at @ref HMH_MIBCHECK_SUPPSET_MASK
      and ending with HMH_MIBCHECK_MINRATE_MASK.
      - Default Value: 0x00000000

      @note
      For a check disabled in MibCheckCfgShowtime the OLR action is done also in
      case of violating the MIB-check and the Event message @ref _MSG_EVT_MIB_CHECK_STATUS_RX_GET_
      is just informing about the violation.
   */
   T_HMH_ParaU32 EventConfig;
} T_HMH_CmdMibCheckRxConfigure;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_MIB_CHECK_RX_CONFIGURE_ ACK_MIB_Check_Rx_Configure
 *  @{
 */

/** Message ID for ACK_MIB_Check_Rx_Configure.  */
#define HMH_ACK_MIB_CHECK_RX_CONFIGURE 0x8843u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_MIB_CHECK_TX_CONFIG_GET_ CMD_MIB_Check_Tx_Config_Get
 *  @{
 */

/** Message ID for CMD_MIB_Check_Tx_Config_Get. */
#define HMH_CMD_MIB_CHECK_TX_CONFIG_GET 0x0842u

/** Message properties for CMD_MIB_Check_Tx_Config_Get. */
#define HMH_CMD_MIB_CHECK_TX_CONFIG_GET_EXTEND (HMH_CMD_MIB_CHECK_TX_CONFIG_GET | PROP_VDSL| PROP_ADSL | PROP_V3_X | PROP_ALL)

/** Reads back the MIB-check parameters for transmit direction configured with @ref _MSG_CMD_MIB_CHECK_TX_CONFIGURE_ . */
typedef struct
{
  /** Number of bytes to be read starting from the "Offset" provided in the
   message header.
  */
   T_HMH_ParaU16 NumRead;
} T_HMH_CmdMibCheckTxConfigGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_MIB_CHECK_TX_CONFIG_GET_ ACK_MIB_Check_Tx_Config_Get
 *  @{
 */

/** Message ID for ACK_MIB_Check_Tx_Config_Get. */
#define HMH_ACK_MIB_CHECK_TX_CONFIG_GET 0x0842u

/** Provides the configured MIB-check parameters for the tranmit direction.
    Same format as @ref _MSG_CMD_MIB_CHECK_TX_CONFIGURE_ (see there for detailed
    description).*/
typedef struct
{
   /** Training Options.
       Bitmap, description starting at @ref HMH_8842_MIBCHECK_LOWTR_EVT_ENA_MASK.
   */
   T_HMH_ParaU16 Parameter0;
   /** Reserved (padding) */
   T_HMH_ParaU16 Res;

   /** High priority MIB-Checks in Training.
      Bitmap selecting high priority MIB-checks during Training. Enabled means
      here "high priority" check, disabled means "low priority".
      See description starting at @ref HMH_MIBCHECK_SUPPSET_MASK and ending with
      @ref HMH_MIBCHECK_MP_DP_FOR_RP0_MASK.
   */
   T_HMH_ParaU32 MibCheckCfgTraining;

   /** MIB-Checks in Showtime.
      Bitmap, description starting at @ref HMH_MIBCHECK_SUPPSET_MASK and ending
      with @ref HMH_MIBCHECK_MINRATE_MASK.
   */
   T_HMH_ParaU32 MibCheckCfgShowtime;

   /** Event Configuration.
      Bitmap, description starting at @ref HMH_MIBCHECK_SUPPSET_MASK
      and ending with @ref HMH_MIBCHECK_MP_DP_FOR_RP0_MASK.
   */
   T_HMH_ParaU32 EventConfig;
} T_HMH_AckMibCheckTxConfigGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_MIB_CHECK_RX_CONFIG_GET_ CMD_MIB_Check_Rx_Config_Get
 *  @{
 */

/** Message ID for CMD_MIB_Check_Rx_Config_Get. */
#define HMH_CMD_MIB_CHECK_RX_CONFIG_GET 0x0843u

/** Message properties for CMD_MIB_Check_Rx_Config_Get. */
#define HMH_CMD_MIB_CHECK_RX_CONFIG_GET_EXTEND (HMH_CMD_MIB_CHECK_RX_CONFIG_GET | PROP_VDSL| PROP_ADSL | PROP_V3_X | PROP_ALL)

/** Reads back the MIB-check parameters for the receive direction configured
    with @ref _MSG_CMD_MIB_CHECK_RX_CONFIGURE_.
*/
typedef struct
{
  /** Number of bytes to be read starting from the "Offset" provided in the
   message header.
  */
   T_HMH_ParaU16 NumRead;
} T_HMH_CmdMibCheckRxConfigGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_MIB_CHECK_RX_CONFIG_GET_ ACK_MIB_Check_Rx_Config_Get
 *  @{
 */

/** Message ID for ACK_MIB_Check_Rx_Config_Get. */
#define HMH_ACK_MIB_CHECK_RX_CONFIG_GET 0x0843u

/** Provides the configured MIB-check parameters for the receive direction.
    Same format as @ref _MSG_CMD_MIB_CHECK_RX_CONFIGURE_ (see there for detailed
    description).
*/
typedef struct
{
    /** Training Options.
        Bitmap, description starting at @ref HMH_8842_MIBCHECK_LOWTR_EVT_ENA_MASK.
    */
    T_HMH_ParaU16 Parameter0;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res;

    /** High priority MIB-Checks in Training.
       Bitmap selecting high priority MIB-checks during Training. Enabled means
       here "high priority" check, disabled means "low priority".
       See description starting at @ref HMH_MIBCHECK_SUPPSET_MASK and ending with
       HMH_MIBCHECK_MP_DP_FOR_RP0_MASK.
    */
    T_HMH_ParaU32 MibCheckCfgTraining;

    /** MIB-Checks in Showtime.
       Bitmap, description starting at @ref HMH_MIBCHECK_SUPPSET_MASK and ending
       with @ref HMH_MIBCHECK_MINRATE_MASK.
    */
    T_HMH_ParaU32 MibCheckCfgShowtime;

    /** Event Configuration.
       Bitmap, description starting at @ref HMH_MIBCHECK_SUPPSET_MASK
       and ending with HMH_MIBCHECK_MP_DP_FOR_RP0_MASK.
    */
    T_HMH_ParaU32 EventConfig;
} T_HMH_AckMibCheckRxConfigGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SELT_CONFIGURE_ CMD_SELT_Configure
 *  @{
 */

/** Message ID for CMD_SELT_Configure. */
#define HMH_CMD_SELT_CONFIGURE 0x8810u

/** Message properties for CMD_SELT_Configure. */
#define HMH_CMD_SELT_CONFIGURE_EXTEND (HMH_CMD_SELT_CONFIGURE | PROP_VDSL | PROP_ADSL |PROP_V3_X | PROP_IDLE)


/** PSD Compliance Mode.
SELT transmit mode where all PSD configuration settings (level, shape) are considered,
but might be further restricted by a distortion detection mechanism.
In VDSL the transmit PSD is shaped by @ref _MSG_CMD_PSD_BREAKPOINTS_TX_SET_ relative
to the MAXNOMPSDds configured by @ref _MSG_CMD_PSD_TX_SET_.
In ADSL2/2+ mode @ref _MSG_CMD_TSSI_TX_ADSL_SET_ is to be used for PSD shaping.
*/
#define HMH_8810_SELT_PSD_COMPLIANCE_MODE   0
/** Flat PSD Mode.
SELT transmit mode where all PSD configuration settings (level, shape) are ignored
and the transmit signal is sent with the maximum possible value of -40 dBm/Hz, unless
further limited by a distortion detection mechanism.
*/
#define HMH_8810_SELT_FLAT_PSD_MODE         1
/** High Performance Mode.
SELT transmit mode where all PSD configuration settings (level, shape) are ignored
and the transmit signal is sent with the highest possible value not causing
distortion minus a configurable power cutback value (see PcbHighPerf).
The power level might be far above the standard PSD mask.
*/
#define HMH_8810_SELT_HIGH_PERFORMANCE_MODE 2

    /** UER Inversion Port.
    Indicates to the FW if the port of the device will provide an inverted signal
    for an UER measurement which has to be reversed for averaging over several ports.
    - VNX_TRUE
    - VNX_FALSE
    - Default Value: VNX_FALSE
    @note
    This is linecard specific setting. Currently needed for Geminax-V3 only, thus for
    VINAX-V3 always set to FALSE.
    */
#define HMH_8810_UER_INVERSION_PORT_MASK 0x0100u
/** Parameter0: Bit offset of HMH_8810_UER_INVERSION_PORT_MASK. */
#define HMH_8810_UER_INVERSION_PORT_POS 8


/** Parameter0: Measurement time compliant Selt UER.
      - Default Value: @ref VNX_ENABLE
*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#define HMH_8810_UER_MEASUREMENT_TIME_MASK 0x0080u
/** Parameter0: Bit offset of HMH_8810_UER_MEASUREMENT_TIME_MASK. */
#define HMH_8810_UER_MEASUREMENT_TIME_POS 7


/** Parameter0: Transmit Mode.
    - @ref HMH_8810_SELT_PSD_COMPLIANCE_MODE
    - @ref HMH_8810_SELT_FLAT_PSD_MODE
    - @ref HMH_8810_SELT_HIGH_PERFORMANCE_MODE
    - Default Value: @ref HMH_8810_SELT_PSD_COMPLIANCE_MODE
*/
#define HMH_8810_TRANSMIT_MODE_MASK 0x0060u
/** Parameter0: Bit offset of HMH_8810_TRANSMIT_MODE_MASK. */
#define HMH_8810_TRANSMIT_MODE_POS 5
/** Parameter0: Policy if CPE exists:  Abort.
    Selects the behaviour for the case that a CPE is detected. Thus only
    effective if "CPE detection" is enabled. The SELT measurement process is
    either aborted or continued. In case of abortion the modem FSM goes to FAIL
    state reporting a system error @ref E_UNKNOWN and the suberror code
    of  0xB (=No SELT measurements done due to CPE being connected)
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8810_POLICY_IF_CPE_MASK 0x0010u
/** Parameter0: Bit offset of HMH_POLICY_IF_CPE_MASK. */
#define HMH_8810_POLICY_IF_CPE_POS 4
/** Parameter0: CPE Detection.
   Enables/Disables a CPE detection procedure done before the QLN/UER
   measurements.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8810_CPE_DETECT_MASK 0x0008u
/** Parameter0: Bit offset of HMH_CPE_DETECT_MASK. */
#define HMH_8810_CPE_DETECT_POS 3
/** Parameter0: UER Format Control.

   Controls the output format of the Uncalibrated Echo Response (UER)
   measurement results delivered with ACK_SELT_UER_Get.
   - @ref FLOATINGP

   @note
   SELT data are watermarked.
*/
#define HMH_8810_SELT_2_MASK 0x0004u
/** Parameter0: Bit offset of HMH_8810_SELT_2_MASK. */
#define HMH_8810_SELT_2_POS 2
/** Parameter0: UER Control.
   Controls if the Uncalibrated Echo Response (UER) measurement is performed by
   the SELT test.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_8810_SELT_1_MASK 0x0002u
/** Parameter0: Bit offset of HMH_8810_SELT_1_MASK. */
#define HMH_8810_SELT_1_POS 1
/** Parameter0: QLN Control.
   Controls if the Quiet-Line Noise (QLN) measurement is performed by the SELT
   test.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_8810_SELT_0_MASK 0x0001u
/** Parameter0: Bit offset of HMH_8810_SELT_0_MASK. */
#define HMH_8810_SELT_0_POS 0
/** FreqSpacing: QLN for 8.6 kHz Tone Frequency Spacing.

   If the SELT test contains a QLN measurement (SELT0 enabled), it selects if a
   measurement with 8.6 kHz tone spacing has to be done.
   The measurement results are retrieved by @ref _MSG_CMD_SELT_QLN_8K_GET_.
   - Default Value: @ref VNX_DISABLE

   @note
   Not supported yet. (For VINAX-L only.)
*/
#define HMH_8810_QLN_FREQ_SPACE8_MASK 0x0002u
/** FreqSpacing: Bit offset of HMH_8810_QLN_FREQ_SPACE8_MASK. */
#define HMH_8810_QLN_FREQ_SPACE8_POS 1
/** FreqSpacing: QLN for 4.3 kHz Tone Frequency Spacing.

    If the SELT test contains a QLN measurement (SELT0 enabled), it selects if a
    measurement with 4.3 kHz tone spacing has to be done.
    The measurement results are retrieved by @ref _MSG_CMD_SELT_QLN_4K_GET_.
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8810_QLN_FREQ_SPACE4_MASK 0x0001u
/** FreqSpacing: Bit offset of HMH_8810_QLN_FREQ_SPACE4_MASK. */
#define HMH_8810_QLN_FREQ_SPACE4_POS 0
/** Configures the parameters for single-ended line testing (SELT). */
typedef struct
{
    /** Parameter0: Config Bitmap.
    Bitmap with SELT configuration parameters starting from @ref HMH_8810_UER_MEASUREMENT_TIME_MASK.
    */
    T_HMH_ParaU16 Parameter0;
    /** Maximum Measurement Time for QLN.
    The QLN measurement time can be limited by this parameter. It has to be
    programmed in number of seconds in the range of 1 to 240 seconds.
    - Default Value: 2D
    */
    T_HMH_ParaU16 MeasTimeQln;
    /** Maximum Measurement Time for UER.
    The UER measurement time can be limited by this parameter. It has to be
    programmed in number of seconds in the range of 5 to 240 seconds.
    - Default Value: 90D
    */
    T_HMH_ParaU16 MeasTimeUer;
    /** First UER Tone.
    Subcarrier index of the first tone transmitted for UER measurement.
    - Default Value: 5D
    - Min. Value: 1D
    - Max. Value: 4095 (VDSL)
    - Max. Value: 255 (ADSL)
    */
    T_HMH_ParaU16 Tone1stUer;
    /** Last UER Tone.
    Subcarrier index of the last tone transmitted for UER measurement.
    - Default Value: 255D
    - Min. Value: 1D
    - Max. Value: 4095D (VDSL)
    - Max. Value: 255D (ADSL)
    */
    T_HMH_ParaU16 ToneLastUer;
    /** First QLNTone.
    Subcarrier index of the first tone for QLN measurement.
    - Default Value: 0D
    - Min. Value: 0D
    - Max. Value: 4095D (VDSL)
    - Max. Value: 511D (ADSL)
    */
    T_HMH_ParaU16 Tone1stQln;
    /** Last QLN Tone.
    Subcarrier index of the last tone for QLN measurement.
    - Default Value: 4095 (VDSL)
    - Default Value: 511 (ADSL)
    - Min. Value: 0D
    - Max. Value: 4095 (VDSL)
    - Max. Value: 511 (ADSL)
    */
    T_HMH_ParaU16 ToneLastQln;
    /** FreqSpacing.
        Bitmap for selecting the frequency spacing of QLN measurements. */
    T_HMH_ParaU16 FreqSpacing;
    /** Timeout for CPE Detection.
    Time window (in 1s steps) for monitoring handshake tones
    - Resolution: 1 s
    - Min. Value: 1D
    - Max. Value: 20D
    - Default Value: 4D
    */
    T_HMH_ParaU16 Timeout;
    /** PCB Value.
    Power cutback value for the "High Performance Mode" (see @ref HMH_8810_SELT_HIGH_PERFORMANCE_MODE)
    - Resolution: 1D
    - Min. Value: 0D
    - Max. Value: 200D
    - Default Value: 0D

    @note
    The Max. value of 200 corresponding to 20 dB.
    */
    T_HMH_ParaU16 PcbHighPerf;
    /** Target UER SNR.
    Target SNRus for the Uncalibrated Echo Response (UER) measurement. Once this
    target is reached on all measured tones, the modem will stop the measurement
    and consider it completed.

    - Range: 0 to 120 dB
    - Resolution: 1 dB
    - Special Value: FFFFH; There is no target SNR (best effort SNR shall be achieved).
    - Default Value: FFFFH

    @note
    -# The total measurement time remains limited by configured MeasTimeUer even
       if the target UER SNR is not yet reached.
    -# By definition the UER SNR can be directly derived from the UER variance as:
       UER SNR = - uncalEchoVar in dB.
    */
    T_HMH_ParaU16 TarSnrUer;
} T_HMH_CmdSeltConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SELT_CONFIGURE_ ACK_SELT_Configure
 *  @{
 */

/** Message ID for ACK_SELT_Configure. */
#define HMH_ACK_SELT_CONFIGURE 0x8810u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DELT_CALIBRATION_TX_SET_ CMD_DELT_Calibration_Tx_Set
 *  @{
 */

/** Message ID for CMD_DELT_Calibration_Tx_Set. */
#define HMH_CMD_DELT_CALIBRATION_TX_SET 0x8840u

/** Message properties for CMD_DELT_Calibration_Tx_Set. */
#define HMH_CMD_DELT_CALIBRATION_TX_SET_EXTEND (HMH_CMD_DELT_CALIBRATION_TX_SET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Sends calibration information in transmit direction for loop diagnostic mode.
    It is the responsibility of the manufacturer to provide the data.

    @note
    To be sent once before the transition into loop diagnostic mode takes place.
    The data is used for recalculating of diagnostic measurements without the
    transmit high-pass filter function and is external circuit specific.
*/
typedef struct
{
    /** Number of Breakpoints.
       Number of breakpoints for compensation envelope
       - Min. Value: 1D
       - Max. Value: 32D
    */
    T_HMH_ParaU16 NumBrkpts;
    /** Breakpoint Descriptor for compensation envelope.
    */
    T_HMH_CompBreak Breakpoint[32];
} T_HMH_CmdDeltCalibrationTxSet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DELT_CALIBRATION_TX_SET_ ACK_DELT_Calibration_Tx_Set
 *  @{
 */

/** Message ID for ACK_DELT_Calibration_Tx_Set. */
#define HMH_ACK_DELT_CALIBRATION_TX_SET 0x8840u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DELT_CALIBRATION_RX_SET_ CMD_DELT_Calibration_Rx_Set
 *  @{
 */

/** Message ID for CMD_DELT_Calibration_Rx_Set. */
#define HMH_CMD_DELT_CALIBRATION_RX_SET 0x8841u

/** Message properties for CMD_DELT_Calibration_Rx_Set. */
#define HMH_CMD_DELT_CALIBRATION_RX_SET_EXTEND (HMH_CMD_DELT_CALIBRATION_RX_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)


/** Sends calibration information in receive direction for "per-tone" test parameters".
    It is effective for loop diagnostic mode (DELT), Showtime and DMTscope measurements.
    It is the responsibility of the manufacturer to provide the data.

    @note
    To be sent once in IDLE, before the transition to loop diagnostic mode or
    TEST state (DMTscope) or a "normal" line initialization.
    The data is used for recalculating of diagnostic measurements without the
    transmit high-pass filter function and is external circuit specific.
*/
typedef struct
{
   /**  Selector.
    DSL Mode Selector specifying for which DSL flavour the subsequent parameter
    set of the message is valid.
   */
   T_HMH_CmdDeltCalibrationRxSetSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** Configuration values. */
    T_HMH_CmdDeltCalibrationRxSetSingle tCmdDeltCalibrationRxSetSingle;
} T_HMH_CmdDeltCalibrationRxSet;

/** @} */
/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DELT_CALIBRATION_RX_SET_ ACK_DELT_Calibration_Rx_Set
 *  @{
 */

/** Message ID for ACK_DELT_Calibration_Rx_Set. */
#define HMH_ACK_DELT_CALIBRATION_RX_SET 0x8841u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ADSL_L2_LINE_CONFIGURE_ CMD_ADSL_L2_Line_Configure
 *  @{
 */

/** Message ID for CMD_ADSL_L2_Line_Configure.  */
#define HMH_CMD_ADSL_L2_LINE_CONFIGURE 0x8D1Eu

/** Message properties for CMD_ADSL_L2_Line_Configure.  */
#define HMH_CMD_ADSL_L2_LINE_CONFIGURE_EXTEND (HMH_CMD_ADSL_L2_LINE_CONFIGURE | PROP_ADSL | PROP_V3_X | PROP_IDLE | PROP_SHOWTIME)

/** Configures the L2 low-power mode line related parameters. The L2 mode itself
has to be enabled with @ref _MSG_CMD_MODEM_FSM_OPTIONS_SET_ .
*/
typedef struct
{
    /** Maximum aggregate transmit power reduction per L2 power trim(L2-ATPR).
    (Section 7.3.1.1.7 of G.997) \n
    This is the maximum aggregate transmit power reduction per L2 power trim
    (L2-ATPR) in 1 dB units.
    In case of the 1st L2 trim it is the maximum PCB referring to REFPSD (REFPSD
    = NOMPSD - actual L0 PCB).

    Application of cut-backs can be repeated until the ATU-R rejects further
    power trims (see ACK_ADSL_L2_ReqFailReasonGet) or until the power trim
    reaches/exceeds the total amount specified with L2_ATPRT.

    - Min. Value: 0D
    - Max. Value: 31D
    - Default Value: 20D
    */
    T_HMH_ParaU16 L2Atpr;
    /** Maximum aggregate transmit power reduction in L2 mode (L2-ATPRT).
    (Section 7.3.1.1.9 of G.997)

    The L2-ATPRT limits the number of successive power trims by defining a
    maximum amount of power reduction.
    - Min. Value: 0D
    - Max. Value: 31D
    - Default Value: 20D

    @note
    Needed for automatic L2 handling and manual L2 handling
    Due to interoperability issue with various CPEs, it is not recommended to use
    values greater than 20 dB.
    */
    T_HMH_ParaU16 L2Atprt;
    /** Time between successive Power Trims (L2-TIME).
    (Section 7.3.1.1.6 of G.997)

    See explanation of L2_ATPR.
    The time duration is given in seconds. It is not recommended to set this
    value to zero.
    - Min. Value: 0D
    - Max. Value: 1024D
    - Default Value: 1D

    @note
    Needed for automatic L2 handling; ignored in case of manual L2 handling
    G.997.1 range is 0 to 255 (Geminax goes up to 1024.)
    */
    T_HMH_ParaU16 L2Time;
    /** Time between successive L2 Entries (L0-TIME).
    (Section 7.3.1.1.5 of G.997)

    After leaving the L2 mode the VINAX does not return to L2 mode after at least
    L0-TIME seconds have passed.

    This parameter takes effect only, if the feature "Automatic L2 Entry" is
    enabled (bit E9 in message CMD_ModemFSM_OptionsSet).
    - Min. Value: 0D
    - Max. Value: 8192D
    - Default Value: 0D

    @note
    Needed for automatic L2 handling; ignored in case of manual L2 handling
    G.997.1 range is 0 to 255 (Geminax goes up to 8192.)
    */
    T_HMH_ParaU16 L0Time;
    /** Minimum downstream power cut-back when entering L2 Mode.
    This is the minimum power cut-back relative to REFPSD (REFPSD= NOMPSD - actual L0 PCB)
    which is applied when the L2 mode is entered first. Note that additional
    power trims can follow.
    Value is in dB.
    - Default Value: 0000H

    @note
    No G.997 parameter, but the L2 request message sent to the CPE contains the
    minimum PCBds value as absolute value in dB ranging from 0 to 40 dB in 1 dB
    steps (9.4.1.7/G.992.3). The absolute value can be calculated as \n
    L2PcbDsMin_absolute= REFPSD- L2PcbDsMin = NOMPSD - "actual L0 PCB" - L2PcbDsMin.
    */
    T_HMH_ParaU16 L2PcbDsMin;
} T_HMH_CmdAdslL2LineConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ADSL_L2_LINE_CONFIGURE_ ACK_ADSL_L2_Line_Configure
 *  @{
 */

/** Message ID for ACK_ADSL_L2_Line_Configure.  */
#define HMH_ACK_ADSL_L2_LINE_CONFIGURE 0x8D1Eu

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ADSL_L2_BC_CONFIGURE_ CMD_ADSL_L2_BC_Configure
 *  @{
 */

/** Message ID for CMD_ADSL_L2_BC_Configure.  */
#define HMH_CMD_ADSL_L2_BC_CONFIGURE 0x8D2Eu

/** Message properties for CmdAdslL2Bc0Configure.  */
#define HMH_CMD_ADSL_L2_BC_CONFIGURE_EXTEND (HMH_CMD_ADSL_L2_BC_CONFIGURE | PROP_ADSL | PROP_V3_X | PROP_IDLE | PROP_SHOWTIME)

/** Configures bearer channel specific L2 low-power mode parameters. The L2 mode itself
has enabled with @ref _MSG_CMD_MODEM_FSM_OPTIONS_SET_ .
*/
typedef struct
{
    /** Bearer Channel Selector.
    Selector field specifying for which bearer channel (BCx) the subsequent
    parameter set of the message is valid.

    @note
    The Avinax HW supports up to 4 bearer channels. Currently not more than 2
    are needed.
    */
    T_HMH_BcSel tSelector;
    /** Reserved (padding)*/
    T_HMH_ParaU16 Res;
    /** Configuration values. */
    T_HMH_CmdAdslL2BcConfigureSingle tCmdAdslL2BcConfigureSingle;
} T_HMH_CmdAdslL2BcConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ADSL_L2_BC_CONFIGURE_ ACK_ADSL_L2_BC_Configure
 *  @{
 */

/** Message ID for ACK_ADSL_L2_BC_Configure.  */
#define HMH_ACK_ADSL_L2_BC_CONFIGURE 0x8D2Eu

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PMSF_FAIL_EVENT_CONFIGURE_ CMD_PMSF_Fail_Event_Configure
 *  @{
 */

/** Message ID for CMD_PMSF_Fail_Event_Configure.  */
#define HMH_CMD_PMSF_FAIL_EVENT_CONFIGURE 0x8914u

/** Message properties for CMD_PMSF_Fail_Event_Configure.  */
#define HMH_CMD_PMSF_FAIL_EVENT_CONFIGURE_EXTEND (HMH_CMD_PMSF_FAIL_EVENT_CONFIGURE | PROP_VDSL | PROP_ADSL | PROP_V3_X | PROP_IDLE)

/** PmsfFailEvtEnable: L3 REJECT, Bit 2.
   - @ref VNX_DISABLE
   - @ref VNX_ENABLE
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8914_L3_REJECT_MASK 0x0004u
/** Bit offset of HMH_8914_L3_REJECT_MASK.  */
#define HMH_8914_L3_REJECT_POS 2
/** PmsfFailEvtEnable: L2-TRIM REJECT, Bit 1 (ADSL only).
   - @ref VNX_DISABLE
   - @ref VNX_ENABLE
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8914_L2_TRIMREJECT_MASK 0x0002u
/** Bit offset of HMH_8914_L2_TRIMREJECT_MASK.  */
#define HMH_8914_L2_TRIMREJECT_POS 1
/** PmsfFailEvtEnable: L2 REJECT, Bit 0 (ADSL only).
   - @ref VNX_DISABLE
   - @ref VNX_ENABLE
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8914_L2_REJECT_MASK 0x0001u
/** Bit offset of HMH_8914_L2_REJECT_MASK.  */
#define HMH_8914_L2_REJECT_POS 0

/** Enables/Disables the generation of EVENT messages (EVT) for rejected near-end
    initiated PMSF requests individually.
    If set, the modem firmware will send a @ref _MSG_EVT_PMSF_REQ_STATUS_GET_
    when an event happened in the last 1-second interval.
*/
typedef struct
{
   /** PmsfFailEvtEnable: Bitmap with specific PMSF Rejection Events.  */
   T_HMH_ParaU16 PmsfFailEvtEnable;
} T_HMH_CmdPmsfFailEventConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PMSF_FAIL_EVENT_CONFIGURE_ ACK_PMSF_Fail_Event_Configure
 *  @{
 */

/** Message ID for ACK_PMSF_Fail_Event_Configure.  */
#define HMH_ACK_PMSF_FAIL_EVENT_CONFIGURE 0x8914u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SOC_EVENT_CONFIGURE_ CMD_Soc_Event_Configure
 *  @{
 */

/** Message ID for CMD_Soc_Event_Configure.  */
#define HMH_CMD_SOC_EVENT_CONFIGURE 0x8915u

/** Message properties for CMD_Soc_Event_Configure.  */
#define HMH_CMD_SOC_EVENT_CONFIGURE_EXTEND (HMH_CMD_SOC_EVENT_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)



/** SocEventEnable: EVT_RMSG2_Info_Get (VDSL only), Bit 5.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8915_RMSG2_MASK 0x0020u
/** Bit offset of HMH_8915_RMSG2_MASK.  */
#define HMH_8915_RMSG2_POS 5
/** SocEventEnable: EVT_OPMS_Info_Get (VDSL only), Bit 4.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8915_OPMS_MASK 0x0010u
/** Bit offset of HMH_8915_OPMS_MASK.  */
#define HMH_8915_OPMS_POS 4
/** SocEventEnable: EVT_RTX_RPMS_Info_Get (VDSL only), Bit 3.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8915_RTX_RPMS_MASK 0x0008u
/** Bit offset of HMH_8915_RTX_RPMS_MASK.  */
#define HMH_8915_RTX_RPMS_POS 3
/** SocEventEnable: EVT_RTX_OMSG1RMSG2_Info_Get (VDSL only), Bit 2.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8915_RTX_OMSG1RMSG2_MASK 0x0004u
/** Bit offset of HMH_8915_RTX_OMSG1RMSG2_MASK.  */
#define HMH_8915_RTX_OMSG1RMSG2_POS 2
/** SocEventEnable: EVT_RTX_DS_RPARAMS_Info_Get (ADSL only), Bit 1.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8915_RTX_DS_RPARAMS_MASK 0x0002u
/** Bit offset of HMH_8915_RTX_DS_RPARAMS_MASK.  */
#define HMH_8915_RTX_DS_RPARAMS_POS 1
/** SocEventEnable: EVT_RTX_DS_MSG1_Info_Get (ADSL only), Bit 0.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8915_RTX_DS_MSG1_MASK 0x0001u
/** Bit offset of HMH_8915_RTX_DS_MSG1_MASK.  */
#define HMH_8915_RTX_DS_MSG1_POS 0


/** Enables/Disables the generation of specific autonomous EVENT messages (EVT)
    during INIT_TRAIN.
 */
typedef struct
{
   /** SocEventEnable: Bitmap with specific Events during INIT_TRAIN.  */
   T_HMH_ParaU16 SocEventEnable;
} T_HMH_CmdSocEventConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SOC_EVENT_CONFIGURE_ ACK_Soc_Event_Configure
 *  @{
 */

/** Message ID for ACK_Soc_Event_Configure.  */
#define HMH_ACK_SOC_EVENT_CONFIGURE 0x8915u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_MISC_EVENT_CONFIGURE_ CMD_Misc_Event_Configure
 *  @{
 */

/** Message ID for CMD_Misc_Event_Configure.  */
#define HMH_CMD_MISC_EVENT_CONFIGURE 0x8916u

/** Message properties for CMD_Misc_Event_Configure.  */
#define HMH_CMD_MISC_EVENT_CONFIGURE_EXTEND (HMH_CMD_MISC_EVENT_CONFIGURE | PROP_FAST | PROP_XTU_R | PROP_V6_X | PROP_IDLE)


/** EventEnable: EVT_DBG_DRA_Req_Received (FTU-R only), Bit 1.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8916_DRA_RX_REQ_MASK 0x0002u
/** Bit offset of HMH_8916_DRA_RX_REQ_MASK.  */
#define HMH_8916_DRA_RX_REQ_POS 1

/** EventEnable: EVT_DBG_US_Flow_Control_Status_Get (FTU-R only), Bit 0.
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8916_US_FLOW_CONTROL_MASK 0x0001u
/** Bit offset of HMH_8916_US_FLOW_CONTROL_MASK.  */
#define HMH_8916_US_FLOW_CONTROL_POS 0


/** Enables/Disables the generation of miscellaneous autonomous EVENT messages (EVT). */
typedef struct
{
   /** EventEnable: Bitmap with autonomous Event messages.  */
   T_HMH_ParaU16 EventEnable;
} T_HMH_CmdMiscEventConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_MISC_EVENT_CONFIGURE_ ACK_Misc_Event_Configure
 *  @{
 */

/** Message ID for ACK_Misc_Event_Configure.  */
#define HMH_ACK_MISC_EVENT_CONFIGURE 0x8916u

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_CMD_RTX_BEARER_CH_TX_O_SET_ CMD_RTX_Bearer_Ch_Tx_O_Set
 *  @{
 */

/** Message ID for CMD_RTX_Bearer_Ch_Tx_O_Set. */
#define HMH_CMD_RTX_BEARER_CH_TX_O_SET 0x8850u

/** Message properties for CMD_RTX_Bearer_Ch_Tx_O_Set. */
#define HMH_CMD_RTX_BEARER_CH_TX_O_SET_EXTEND (HMH_CMD_RTX_BEARER_CH_TX_O_SET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O |PROP_V6_X | PROP_IDLE)


/** Configures bearer channel 0 for G.INP retransmission in the transmit direction.
    (DS here). In case of G.FAST this is the only possible operation mode.
    In case of VDSL/ADSL, this message has to be sent for using the RTX function.
*/
typedef struct
{
    /** Selector.
     Selector field specifying for which DSL flavour and operation mode the
     subsequent parameter set of the message is valid.
    */
    T_HMH_CmdRtxBearerChTxOSetSel Selector;
    /** Reserved (padding)*/
    T_HMH_ParaU16 Res;
    /** Configuration values. */
    T_HMH_CmdRtxBearerChTxOSetSingle tCmdRtxBearerChTxOSetSingle;
} T_HMH_CmdRtxBearerChTxOSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_RTX_BEARER_CH_TX_O_SET_ ACK_RTX_Bearer_Ch_Tx_O_Set
 *  @{
 */

/** Message ID for ACK_RTX_Bearer_Ch_Tx_O_Set. */
#define HMH_ACK_RTX_BEARER_CH_TX_O_SET 0x8850u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_RTX_BEARER_CH_RX_O_SET_ CMD_RTX_Bearer_Ch_Rx_O_Set
 *  @{
 */

/** Message ID for CMD_RTX_Bearer_Ch_Rx_O_Set. */
#define HMH_CMD_RTX_BEARER_CH_RX_O_SET 0x8857u

/** Message properties for CMD_RTX_Bearer_Ch_Rx_O_Set. */
#define HMH_CMD_RTX_BEARER_CH_RX_O_SET_EXTEND (HMH_CMD_RTX_BEARER_CH_RX_O_SET | PROP_FAST | PROP_VDSL | PROP_XTU_O |PROP_V6_X | PROP_IDLE)


/** Configures bearer channel 0 for G.INP retransmission (RTX) in receive direction
    (US here). In case of G.FAST this is the only possible operation mode.
    In case of VDSL, this message has to be sent for using the RTX function.

    @note
    Upstream RTX can only be used together with downstream RTX, not separately.
*/
typedef struct
{
   /** Selector.
    Selector field specifying for which DSL flavour and operation mode the
    subsequent parameter set of the message is valid.
   */
   T_HMH_CmdRtxBearerChRxOSetSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** Configuration values. */
   T_HMH_CmdRtxBearerChRxOSetSingle tCmdRtxBearerChRxOSetSingle;
} T_HMH_CmdRtxBearerChRxOSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_RTX_BEARER_CH_RX_O_SET_ ACK_RTX_Bearer_Ch_Rx_O_Set
 *  @{
 */

/** Message ID for ACK_RTX_Bearer_Ch_Rx_O_Set. */
#define HMH_ACK_RTX_BEARER_CH_RX_O_SET 0x8857u

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_RTX_OPTIONS_SET_ CMD_RTX_Options_Set
 *  @{
 */

/** Message ID for CMD_RTX_Options_Set. */
#define HMH_CMD_RTX_OPTIONS_SET 0x8858u

/** Message properties for CMD_RTX_Options_Set. */
#define HMH_CMD_RTX_OPTIONS_SET_EXTEND (HMH_CMD_RTX_OPTIONS_SET | PROP_VDSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Configures options for G.INP retransmission (RTX).  */
typedef struct
{
   /** Selector.
    Selector field specifying for which DSL flavour and operation mode the
    subsequent parameter set of the message is valid.
   */
   T_HMH_CmdRtxOptionsSetSel Selector;
   /** Reserved (padding)*/
   T_HMH_ParaU16 Res;
   /** Configuration values. */
    T_HMH_CmdRtxOptionsSetSingle tCmdRtxOptionsSetSingle;
} T_HMH_CmdRtxOptionsSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_RTX_OPTIONS_SET_ ACK_RTX_Options_Set
 *  @{
 */

/** Message ID for ACK_RTX_Options_Set. */
#define HMH_ACK_RTX_OPTIONS_SET 0x8858u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_US_DEINTERLEAVER_MEM_PARTITION_ CMD_US_Deinterleaver_Mem_Partition
 *  @{
 */

/** Message ID for CMD_US_Deinterleaver_Mem_Partition. */
#define HMH_CMD_US_DEINTERLEAVER_MEM_PARTITION 0x8809u

/** Message properties for CMD_US_Deinterleaver_Mem_Partition. */
#define HMH_CMD_US_DEINTERLEAVER_MEM_PARTITION_EXTEND (HMH_CMD_US_DEINTERLEAVER_MEM_PARTITION | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** The message controls the amount of de-interleaver memory which is
    requested by the CO receiver for US de-interleaving. The remaining
    portion is used for DS interleaving. Since the optimal split is different for
    G.INP retransmission mode(s), there are separate parameters for it. Depending
    on the actually selected mode, one or the other will be applied.

    @note
    The VDSL2 standard defines the interleaver/de-interleaver memory as a single
    sized block, i.e. its definition assumes this memory block can be shared by
    the VTU's interleaver and de-interleaver at any ratio as long as the total
    memory (interleaver plus de-interleaver) does not exceed the memory requirements
    from the standard. The interleaver setting is controlled by the CO. The CO
    estimates how much memory is needed for the US de-interleaving, based on it
    specifies to the CPE how much de-interleaving memory it can use for the DS.
    The CPE then chooses the interleaver depth and other framing parameters based
    on the memory restrictions provided by the CO.
*/
typedef struct
{
    /** Memory Split for IFEC mode (= no G.INP RTX).
    Fraction or percentage of the available (de)interleaver memory which is
    requested by the CO receiver for US de-interleaving.
    The format is in 1 percent steps.
    2 Cases are to be distinguished: a "best performance" and "strictly standard
    compliant" case, both are differentiated by an offset value. \n
    "Best performance": offset=0 (Default). \n
    The FW derives the downstream octet values from the configured upstream
    portion and the physical memory.
    - Min. Value: 1D
    - Max. Value: 100D
    - Default Value: 50D

    "Strictly standard compliant": offset=256. \n
    The FW derives the downstream octets from the configured upstream portion
    value and the standardized memory size.
    - Min. Value: 257D
    - Max. Value: 356D
    */
    T_HMH_ParaU16 DeintlvMemPortion;
    /** Memory Split for RTX in DS, no RTX in US.
    Fraction or percentage of the available (de)interleaver memory which is
    requested by the CO receiver for US de-interleaving. \n
    Range, default value and offset as defined for DeintlvMemPortion, see above.
    */
    T_HMH_ParaU16 DeintlvMemPortionRtxDs;
    /** Memory Split for RTX in DS and US.
    Fraction or percentage of the available (de)interleaver memory which is
    requested by the CO receiver for US de-interleaving. \n
    Range, default value and offset as defined for DeintlvMemPortion, see above.
     */
    T_HMH_ParaU16 DeintlvMemPortionRtxDsUs;
} T_HMH_CmdUsDeinterleaverMemPartition;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_US_DEINTERLEAVER_MEM_PARTITION_ ACK_US_Deinterleaver_Mem_Partition
 *  @{
 */

/** Message ID for ACK_US_Deinterleaver_Mem_Partition. */
#define HMH_ACK_US_DEINTERLEAVER_MEM_PARTITION 0x8809u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ATTNDR_CONTROL_ CMD_Attndr_Control
 *  @{
 */

/** Message ID for CMD_Attndr_Control.  */
#define HMH_CMD_ATTNDR_CONTROL 0x880Du

/** Message properties for CMD_Attndr_Control.  */
#define HMH_CMD_ATTNDR_CONTROL_EXTEND (HMH_CMD_ATTNDR_CONTROL | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Controls the attainable net data rate (ATTNDR) calculation. It selects the
    common method for the ATTNDR calculation in both directions and the MDOSPLIT
    to be used in the improved method.
   (Chapter 7.3.1.15 of G.997.1 [12]).  */
typedef struct
{
    /** ATTNDR method.
    Selects the ATTNDR method to be used for both directions.
    - 0: Basic ATTNDR method.     (Existing "old" ATTNDR calculation;
                                    G.993.2 chapter 11.4.1.1.7.1)
    - 1: Improved ATTNDR method 1  (G.993.2 chapter 11.4.1.1.7.2)
    - 2: Improved ATTNDR method 2. (G.993.2 chapter 11.4.1.1.7.2)
       - Default Value: 0D
    */
   T_HMH_ParaU16 AttndrMethod;
   /** ATTNDR_MDOSPLIT for IFEC mode (= no G.INP RTX).
    The parameter ATTNDR_MDOSPLIT defines the percentage of the available
    (de)interleaver memory allocated to the downstream direction to be used in
    the improved calculation methods (1,2) of the ATTNDR. All of the remaining
    MAXDELAYOCTET shall be allocated for use in the upstream direction.

    As for the actual MDO split, 2 cases are to be distinguished:
    a "best performance" and "strictly standard compliant" case, both are
    differentiated by an offset value. \n
    "Best performance": offset=0 (Default). \n
    The FW derives the downstream octet values from the physical memory.
    - Min. Value: 1D
    - Max. Value: 100D
    - Default Value: 50D

   "Strictly standard compliant": offset=256. \n
    - Min. Value: 5D
    - Max. Value: 95D
    - Default Value: 50D

    "Strictly standard compliant": offset=256. \n
    The FW derives the downstream octets from the the standardized memory size.
    - Min. Value: 257D
    - Max. Value: 356D


    Special Values:
    -   0D: valid only if the maximum downstream interleaving delay is configured
           with the special value S1 (1="Lowest Delay")
    - 100D: valid only if the maximum upstream interleaving delay is configured
           with the special value S1 (1="Lowest Delay").

    @note: This parameter configures the ATTNDR memory split as percentage for DS
           as defined in G.993.2. This is opposite to the memory split configured
           for the actual link with @ref _MSG_CMD_US_DEINTERLEAVER_MEM_PARTITION_,
           which configures the US percentage - for backwards compatibility reasons!
   */
   T_HMH_ParaU16 AttndrMdoSplit;
   /** ATTNDR_MDOSPLIT for RTX in DS, no RTX in US.
   Range, default value and offset as defined for AttndrMdoSplit (IFEC), see above.
   */
   T_HMH_ParaU16 AttndrMdoSplitRtxDs;
   /** ATTNDR_MDOSPLIT for RTX in DS and US.
   Range, default value and offset as defined for AttndrMdoSplit (IFEC), see above.
    */
   T_HMH_ParaU16 AttndrMdoSplitRtxDsUs;

} T_HMH_CmdAttndrControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ATTNDR_CONTROL_ ACK_Attndr_Control
 *  @{
 */

/** Message ID for ACK_Attndr_Control.  */
#define HMH_ACK_ATTNDR_CONTROL 0x880Du

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DBG_ATTNDR_CONTROL_ CMD_DBG_Attndr_Control
 *  @{
 */

/** Message ID for CMD_DBG_Attndr_Control.  */
#define HMH_CMD_DBG_ATTNDR_CONTROL 0xB3B2u

/** Message properties for CMD_DBG_Attndr_Control.  */
#define HMH_CMD_DBG_ATTNDR_CONTROL_EXTEND (HMH_CMD_DBG_ATTNDR_CONTROL | PROP_VDSL | PROP_V3_X | PROP_IDLE)

/** Debug message to controls the attainable net data rate (ATTNDR) calculation
    locally at CO. \n
    The contained parameters shall only be effective for the local
    calculation and have no effect for the method selection communication towards
    the CPE. Its purpose is to allow improved local ATTNDR calculation even against
    a CPE which does not support the feature.
*/
typedef struct
{
    /** US ATTNDR method Forced.
    Force the configured ATTNDR method for upstream direction.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE

    @note
    Far-end test parameter read requests have to use the structure of the method
    actually selected and indicated in O-TPS by the CO. \n
    (In case of the basic method, the additional parameters of the "improved" method
    are not allowed to be sent.)
   */
   T_HMH_ParaU16 AttndrMethodForced;
   /** ATTNDR_MDOSPLIT Forced.
    Force the configured ATTNDR_MDOSPLIT to be used for the local calculation of the
    upstream ATTNDR. The parameter shall have no effect on the values communicated
    towards the CPE (MAXDELAYOCTETS_DS, MAXDELAYOCTETS_US).
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
   */
   T_HMH_ParaU16 AttndrMdoSplitForced;
} T_HMH_CmdDbgAttndrControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DBG_ATTNDR_CONTROL_ ACK_DBG_Attndr_Control
 *  @{
 */

/** Message ID for ACK_DBG_Attndr_Control.  */
#define HMH_ACK_DBG_ATTNDR_CONTROL 0xB3B2u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_TEST_TRAFFIC_TEST_CONTROL_ CMD_TEST_Traffic_Test_Control
 *  @{
 */

/** Message ID for CMD_TEST_Traffic_Test_Control.  */
#define HMH_CMD_TEST_TRAFFIC_TEST_CONTROL 0x9607u

/** Message properties for CMD_TEST_Traffic_Test_Control.  */
#define HMH_CMD_TEST_TRAFFIC_TEST_CONTROL_EXTEND (HMH_CMD_TEST_TRAFFIC_TEST_CONTROL | PROP_ADSL | PROP_V3_X | PROP_TEST)

/** ATM Cell Generator Mode: Default.
    In Default mode, the byte pattern to be used for the cell payload
    will not change across ATM cells. All the ATM cells generated will have
    the configured initial byte pattern in the payload bytes P0-P44.
    */
#define HMH_9607_ATM_GEN_MODE_DEFAULT 0
/** ATM Cell Generator Mode: Incremental.
    In Incremental mode, the initial byte pattern used will be the configured
    pattern. From there on for every cell the pattern is incremented by 1.
*/
#define HMH_9607_ATM_GEN_MODE_INCREMENT 1
/** ATM Cell Generator Mode: Random.
    In Random mode, the byte pattern to be used chosen randomly from one cell to
    the other. Here the configured byte pattern is not used.
*/
#define HMH_9607_ATM_GEN_MODE_RANDOM 2

/** Control: ATM Cell Generator Mode.
   Selects the mode for the payload pattern generation. The initial pattern is
   configured with @ref HMH_9607_ATM_BYTE_PATTERN_MASK.
   - @ref HMH_9607_ATM_GEN_MODE_DEFAULT
   - @ref HMH_9607_ATM_GEN_MODE_INCREMENT
   - @ref HMH_9607_ATM_GEN_MODE_RANDOM
   - Default Value: @ref HMH_9607_ATM_GEN_MODE_DEFAULT
*/
#define HMH_9607_ATM_GENERATOR_MODE_MASK 0x000C
/** Bit offset of HMH_9607_ATM_GENERATOR_MODE_MASK.  */
#define HMH_9607_ATM_GENERATOR_MODE_POS 2

/** Control: ATM Traffic Analyzer Enable.
   Enables the ATM traffic analyzer.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_9607_ATM_ANALYZER_ENABLE_MASK 0x0002
/** Bit offset of HMH_9607_ATM_ANALYZER_ENABLE_MASK.  */
#define HMH_9607_ATM_ANALYZER_ENABLE_POS 1

/** Control: ATM Cell Generator Enable.
   Starts the ATM Cell traffic generator.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_9607_ATM_GENERATOR_ENABLE_MASK 0x0001
/** Bit offset of HMH_9607_ATM_GENERATOR_ENABLE_MASK.  */
#define HMH_9607_ATM_GENERATOR_ENABLE_POS 0

/** AtmPayload: ATM Cell Byte Pattern.
   8-Bit parameter carrying the ATM cell payload byte pattern; equal for all
   payload bytes.
*/
#define HMH_9607_ATM_BYTE_PATTERN_MASK 0x00FF
/** Bit offset of HMH_9607_ATM_BYTE_PATTERN_MASK.  */
#define HMH_9607_ATM_BYTE_PATTERN_POS 0

/** Controls the ATM cell generator and analyzer mode of operation. They are used
    for traffic tests and are applicable "per DSL port" for bearer channel 0 in
    ADSL2/2+.
    The number of cells and the cell payload are configurable, the cell header
    is not. The cell header bytes 0 to 3 are a sequence ID starting from a value
    of 0x00000002. It will be incremented after the generation of every ATM cell,
    wrapping around to 0x00000002 after reaching 0xFFFFFFFF.

    @note
    - IMA operation mode is disabled for the test so that cell discarding is
      active: received IDLE cells are dropped and all cells with HEC error
      are discarded.

    @remark
    -# Configure the ATM cell generator and analyzer mode of operation using
        this message (@ref _MSG_CMD_TEST_TRAFFIC_TEST_CONTROL_ ).
    -# Start the ATM traffic test D2D loopback with @ref _MSG_CMD_TEST_TX_CONTROL_SET_,
       (TxControl= @ref TSM_8408_D2D_LOOP_MODE) and the desired D2D Net Data Rate
       (D2dNetRate).
    -# Read the traffic analyzer's counters by @ref _MSG_CMD_TEST_ANALYZER_ATM_STATS_GET_ .
*/
typedef struct
{
   /** Control.
     Bitmap, description starting at @ref HMH_9607_ATM_GENERATOR_MODE_MASK.
   */
   T_HMH_ParaU16 Control;
   /** Payload.
   The ATM cell payload byte pattern. Description starting
   at @ref HMH_9607_ATM_BYTE_PATTERN_MASK. The pattern is equal for all payload
   bytes.
   */
   T_HMH_ParaU16 AtmPayload;
   /** Number of ATM Cells.
   Number of ATM Cells to be generated.
   - Min. Value: 0H
   - Max. Value: FFFFFFFEH
   - Special Value: FFFFFFFFH; "Continuous mode" where cells are generated as
     long as the generator remains enabled (@ref HMH_9607_ATM_GENERATOR_ENABLE_MASK).
   - Default Value: FFFFFFFFH
   */
   T_HMH_ParaU32 NumAtmCells;
   } T_HMH_CmdTestTrafficTestControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_TEST_TRAFFIC_TEST_CONTROL_ ACK_TEST_Traffic_Test_Control
 *  @{
 */

/** Message ID for ACK_TEST_Traffic_Test_Control.  */
#define HMH_ACK_TEST_TRAFFIC_TEST_CONTROL 0x9607u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PAF_HS_O_CONTROL_ CMD_PAF_HS_O_Control
 *  @{
 */

/** Message ID for CMD_PAF_HS_O_Control. */
#define HMH_CMD_PAF_HS_O_CONTROL 0x9160u

/** Message properties for CMD_PAF_HS_O_Control. */
#define HMH_CMD_PAF_HS_O_CONTROL_EXTEND (HMH_CMD_PAF_HS_O_CONTROL | PROP_FAST | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_IDLE)


/** 'Set if clear' command as defined in IEEE 802.3, chapter 61.4.7.1) .
     (Register 6.16, Bit 1:0) */
#define HMH_9160_PAF_DISCOVERY_CMD_SET_IF_CLEAR     0
/** No discovery handshake transaction is triggered.  (Register 6.16, Bit 1:0) */
#define HMH_9160_PAF_DISCOVERY_CMD_READY               1
/** 'Discovery register Get' command.
(as defined in IEEE 802.3, chapter 61.4.7.1)
The command reads the discovery code which is sent from CPE to CO with the CLR message.
*/
#define HMH_9160_PAF_DISCOVERY_CMD_GET                    2
/** 'Clear if same' command as defined in IEEE 802.3, chapter 61.4.7.1) \n
     (Register 6.16, Bit 1:0) */
/* Value 2 unused here, it is the discovery Get in IEEE 802.3 */
#define HMH_9160_PAF_DISCOVERY_CMD_CLEAR_IF_SAME   3
/** 'Reset' is a successfully clearing 'Clear if same' command. Both the remote_discovery_register and
     the PME_Aggregate_register are cleared. (See IEEE 802.3, chapter 61.2.2.8.3, item a))
 */
#define HMH_9160_PAF_DISCOVERY_CMD_RESET                 4
/** A combined transaction consisting of 'Reset' and 'Set if clear', executed in
     a single handshake session.
 */
#define HMH_9160_PAF_DISCOVERY_CMD_SET                     5

/** 'PME aggregation Set' handshake transaction as defined in IEEE 802.3, chapter 61.4.7.2). */
#define HMH_9160_PAF_AGGREGATE_CMD_SET       0
/** No PME aggregate handshake transaction is triggered. */
#define HMH_9160_PAF_AGGREGATE_CMD_READY   1
/** 'PME aggregation Get' ' command.
(as defined in IEEE 802.3, chapter 61.4.7.2)
*/
#define HMH_9160_PAF_AGGREGATE_CMD_GET        2

/** Parameter0: PAF Enable.
    EFM Bonding Enable/Disable  (PCS Control Register 3.61, Bit 0).
     - @ref VNX_ENABLE
     - @ref VNX_DISABLE
     - Default Value: @ref VNX_DISABLE
    
    @note
    All other parameters in this message are relevant only if PAF is enabled.
*/
#define HMH_9160_PAF_ENABLE_MASK 0x0001u
/** Parameter0: Bit offset of HMH_9160_PAF_ENABLE_MASK. */
#define HMH_9160_PAF_ENABLE_POS 0

/** PafHsCmd: Link Partner PME Aggregate Data (Register 6.23, Bit 0).
    The configured value is transmitted to the CPE during handshake in case of an
    'PME aggregation Set' command.
    - @ref VNX_NOBOND
    - @ref VNX_BOND
    - Default Value: @ref VNX_NOBOND
*/
#define HMH_9160_PAF_AGGREGATE_DATA_MASK 0x0080u
/** PafHsCmd: Bit offset of HMH_9160_PAF_AGGREGATE_DATA_MASK   */
#define HMH_9160_PAF_AGGREGATE_DATA_POS 7

/** PafHsCmd: Link Partner PME Aggregate Control (Register 6.21).
    Aggregation control, used to read and write the remote PME Aggregate
    register.
    - @ref HMH_9160_PAF_AGGREGATE_CMD_READY
    - @ref HMH_9160_PAF_AGGREGATE_CMD_SET
    - @ref HMH_9160_PAF_AGGREGATE_CMD_GET
    - Default Value:  @ref HMH_9160_PAF_AGGREGATE_CMD_READY
    
    @note
    -# If an action of only one phase shall be run, the control for the unused one must be
    set to "Ready" and the used one must be set to a different value.
    -# Different to VINAX-Rev. 2: Discovery and aggregation can now be requested simultaneously.
*/
#define HMH_9160_PAF_AGGREGATE_CMD_MASK 0x0030u
/** PafHsCmd: Bit offset of HMH_9160_PAF_AGGREGATE_CMD_MASK. */
#define HMH_9160_PAF_AGGREGATE_CMD_POS 4

/** PafHsCmd: Discovery Commands.
    Discovery control commands, used to query and manipulate the remote discovery
    register. The commands trigger either atomic handshake transactions as defined in
    IEEE 802.3 61.4.7.1 or combinations of such.
    - @ref HMH_9160_PAF_DISCOVERY_CMD_READY
    - @ref HMH_9160_PAF_DISCOVERY_CMD_SET_IF_CLEAR
    - @ref HMH_9160_PAF_DISCOVERY_CMD_GET
    - @ref HMH_9160_PAF_DISCOVERY_CMD_CLEAR_IF_SAME
    - @ref HMH_9160_PAF_DISCOVERY_CMD_RESET
    - @ref HMH_9160_PAF_DISCOVERY_CMD_SET
    - Default Value:  @ref HMH_9160_PAF_DISCOVERY_CMD_READY

    @note
    -# If an action of only one phase shall be run, the control for the unused one must be
    set to "Ready" and the used one must be set to a different value.
    -# Different to VINAX-Rev. 2: Discovery and aggregation can now be requested simultaneously.

*/
#define HMH_9160_PAF_DISCOVERY_CMD_MASK 0x0007u
/** PafHsCmd: Bit offset of HMH_9160_PAF_DISCOVERY_CMD_MASK. */
#define HMH_9160_PAF_DISCOVERY_CMD_POS 0


/** The message is used at a (bonding capable) CO to enable bonding (PAF) and to 
    control the GHS aggregation discovery and aggregation processes. The register 
    numbers used in the parameter description refer to IEEE 802.3 Clause 45.
    
    @note
    A single port CO can use it to debug/test the G.Hs bonding part of a bonding CPE.
 */ 
typedef struct
{
    /** Parameter0.
    Bitmap, description starting at @ref HMH_9160_PAF_ENABLE_MASK.
    */
    T_HMH_ParaU16 Parameter0;
    
    /** G.HS PAF Commands.
    Bitmap, description starting at @ref HMH_9160_PAF_DISCOVERY_CMD_SET_IF_CLEAR. */
    T_HMH_ParaU16 PafHsCmd;
    
    /** Discovery Code.
    Aggregation Discovery Code, 48-bit value (Registers 6.18-6.20) according to
    IEEE 802.3 chapter 45.2.6.8. The configured value is transmitted to the CPE during
    handshake in case of "Set if Clear" and "Clear if same" commands.
    
    - Default Value: 0H
    */
    T_HMH_PafDiscoveryCode tDiscoveryCode;
} T_HMH_CmdPafHsOControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PAF_HS_O_CONTROL_ ACK_PAF_HS_O_Control
 *  @{
 */

/** Message ID for ACK_PAF_HS_O_Control. */
#define HMH_ACK_PAF_HS_O_CONTROL 0x9160u

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PAF_HS_O_CONTROL_GET_ CMD_PAF_HS_O_Control_Get
 *  @{
 */

/** Message ID for CMD_PAF_HS_O_Control_Get. */
#define HMH_CMD_PAF_HS_O_CONTROL_GET 0x1160u

/** Message properties for CMD_PAF_HS_O_Control_Get. */
#define HMH_CMD_PAF_HS_O_CONTROL_GET_EXTEND (HMH_CMD_PAF_HS_O_CONTROL_GET | PROP_FAST | PROP_VDSL | PROP_XTU_O | PROP_V6_X | PROP_ALL)

/** Read-back message for the parameters configured with @ref _MSG_CMD_PAF_HS_O_CONTROL_. 

    @note
    The message is normally used with a (bonding capable) CO.
    A single port CO could use it to debug/test the G.Hs bonding part of a bonding CPE.
*/
typedef struct
{
    /** Number of bytes to be read starting from the "Offset" provided in the
    message header.
    */
    T_HMH_ParaU16 NumRead;
} T_HMH_CmdPafHsOControlGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PAF_HS_O_CONTROL_GET_ ACK_PAF_HS_O_Control_Get
 *  @{
 */

/** Message ID for ACK_PAF_HS_O_Control_Get. */
#define HMH_ACK_PAF_HS_O_CONTROL_GET 0x1160u

/** Provides configured PAF bonding parameters; same format as
   @ref _MSG_CMD_PAF_HS_O_CONTROL_ (details see there).
*/
typedef struct
{
   /** Parameter0. */
   T_HMH_ParaU16 Parameter0;
   /** PAF G.HS Commands.
   Bitmap, description starting at @ref HMH_9160_PAF_DISCOVERY_CMD_SET_IF_CLEAR. */
   T_HMH_ParaU16 PafHsCmd;
   /** Discovery Code.
   Aggregation Discovery Code, 48-bit value (Registers 6.18-6.20) according to
   IEEE 802.3 chapter 45.2.6.8. The configured value is transmitted to the CPE during
   handshake in case of "Set if Clear" and "Clear if same" commands.
   */
   T_HMH_PafDiscoveryCode tDiscoveryCode;
} T_HMH_AckPafHsOControlGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PAF_HS_R_CONTROL_ CMD_PAF_HS_R_Control
 *  @{
 */

/** Message ID for CMD_PAF_HS_R_Control. */
#define HMH_CMD_PAF_HS_R_CONTROL 0x9161u

/** Message properties for CMD_PAF_HS_R_Control. */
#define HMH_CMD_PAF_HS_R_CONTROL_EXTEND (HMH_CMD_PAF_HS_R_CONTROL | PROP_FAST | PROP_VDSL | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** Parameter0: PAF Enable.
    EFM Bonding Enable/Disable  (PCS Control Register 3.61, Bit 0).
     - @ref VNX_ENABLE
     - @ref VNX_DISABLE
     - Default Value: @ref VNX_DISABLE
    
    @note
    All other parameters in this message are relevant only if PAF is enabled.
*/
#define HMH_9161_PAF_ENABLE_MASK 0x0001u
/** Parameter0: Bit offset of HMH_9161_PAF_ENABLE_MASK. */
#define HMH_9161_PAF_ENABLE_POS 0

/** The message is used at CPE to enable bonding (PAF) and to configure the PME-ID
    of the bonding device.
 */ 
typedef struct
{
    /** Parameter0.
    Bitmap, description starting at @ref HMH_9161_PAF_ENABLE_MASK.
    */
    T_HMH_ParaU16 Parameter0;
    
    /** PME ID.
    PME identification number according to IEEE 802.3, Clause 30. The number is 
    unique for each line of a bonding group. It is never greater than the 
    PAF group size. (see 30.11.2.1.1)
    Min. value: 0D
    Max. value: 1D
    */
    T_HMH_ParaU16 PmeId;    
} T_HMH_CmdPafHsRControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PAF_HS_R_CONTROL_ ACK_PAF_HS_R_Control
 *  @{
 */

/** Message ID for ACK_PAF_HS_R_Control. */
#define HMH_ACK_PAF_HS_R_CONTROL 0x9161u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PAF_HS_R_CONTROL_GET_ CMD_PAF_HS_R_Control_Get
 *  @{
 */

/** Message ID for CMD_PAF_HS_R_Control_Get. */
#define HMH_CMD_PAF_HS_R_CONTROL_GET 0x1161u

/** Message properties for CMD_PAF_HS_R_Control_Get. */
#define HMH_CMD_PAF_HS_R_CONTROL_GET_EXTEND (HMH_CMD_PAF_HS_R_CONTROL_GET | PROP_FAST | PROP_VDSL | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Read-back message for the parameters configured with @ref _MSG_CMD_PAF_HS_R_CONTROL_. */
typedef struct
{
    /** Number of bytes to be read starting from the "Offset" provided in the
    message header.
    */
    T_HMH_ParaU16 NumRead;
} T_HMH_CmdPafHsRControlGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PAF_HS_R_CONTROL_GET_ ACK_PAF_HS_R_Control_Get
 *  @{
 */

/** Message ID for ACK_PAF_HS_R_Control_Get. */
#define HMH_ACK_PAF_HS_R_CONTROL_GET 0x1161u

/** Provides configured PAF bonding parameters; same format as
    @ref _MSG_CMD_PAF_HS_R_CONTROL_ (see details there).
*/
typedef struct
{
    /** Parameter0. */
    T_HMH_ParaU16 Parameter0;
    /** PME ID.
    PME identification number according to IEEE 802.3, Clause 30. The number is 
    unique for each line of a bonding group. It is never greater than the 
    PAF group size. (see 30.11.2.1.1)
    */
    T_HMH_ParaU16 PmeId;    
} T_HMH_AckPafHsRControlGet;

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_EVT_MEMORY_WATCHDOG_ EVT_Memory_Watchdog
*  @{
*/

/* #0x33B4u is a DBG Msg ID used in FS2 and FS4 */

/** Message ID for EVT_Memory_Watchdog. */
#define HMH_EVT_MEMORY_WATCHDOG 0x0207u

/** Message properties for EVT_Memory_Watchdog.  */
#define HMH_EVT_MEMORY_WATCHDOG_EXTEND (HMH_EVT_MEMORY_WATCHDOG | PROP_VDSL | PROP_ADSL | PROP_V3_X | PROP_ALL)

/** The memory watchdog function has detected a memory failure. This function
    does a periodic checksum calculation of certain code memory blocks and
    compares them against the expected original values. In case of a mismatch
    this Event is generated if enabled with @ref _MSG_CMD_MODEM_FSM_EVENT_CONFIGURE_.

    @note
    FW versions w.V.x.y.z.a with V<5 used the (debug) message ID 0x33B4 with this message.
*/
typedef struct
{
   /** Start address of the memory range containing the failure. */
   T_HMH_ParaU32 FirstAddress;
   /** Stop address of the memory range containing the failure. */
   T_HMH_ParaU32 StopAddress;
   /** Segment number of the affected memory.
       - Zero: On-slice memory (ICCM - Instruction Closely Coupled Memory)
       - Non-zero: Global memory (OCM)
   */
   T_HMH_ParaU16 CurrentSegment;
} T_HMH_EvtMemoryWatchdog;

/** @} */

/*======================================================================*/
/*============== command border ========================================*/
/*======================================================================*/
 /** @addtogroup _MSG_CMD_MODEM_FSM_FREEZE_ CMD_Modem_FSM_Freeze
 *  @{
 */

/** Message ID for CMD_Modem_FSM_Freeze. */
#define HMH_CMD_MODEM_FSM_FREEZE 0x880Bu

/** Message properties for CMD_Modem_FSM_Freeze. */
#define HMH_CMD_MODEM_FSM_FREEZE_EXTEND (HMH_CMD_MODEM_FSM_FREEZE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)


/** FreezePoint: None. (=Disabled).
    No freeze point selected.
*/
#define HMH_880B_FREEZE_OFF 0
/** FreezePoint: HS C-TONES (CO only).
    Freeze when sending handshake tones ("C-TONES").
*/
#define HMH_880B_FREEZE_HS_CTONES 1
/** FreezePoint: C-REVERB-3 (ADSL-CO only).
    Freeze during Training phase when sending C-REVERB-3 (=without cyclic prefix).
*/
#define HMH_880B_FREEZE_C_REVERB3 2
/** FreezePoint: PERIODIC (VDSL-CO/CPE and ADSL-CPE).
    Freeze during the Channel Discovery phase when sending following periodic signal
    (without cyclic extension):
    - CO: O-P-PERIODIC-1
    - CPE: R-P-PERIODIC-1 (VDSL) or R-REVERB-2(ADSL)
*/
#define HMH_880B_FREEZE_PERIODIC1 3
/** FreezePoint: CHDISC2 (VDSL-CO/CPE and ADSL-CPE).
    Freeze during the Channel Discovery phase when sending following signal
    (with cyclic extension):
    - CO: O-P-CHANNEL DISCOVERY 2; The transmit PSD is the channel discovery
          downstream PSD (CDPSDds) as indicated in O-Signature parameter 6.
    - CPE: R-P-CHANNEL DISCOVERY 2 (VDSL) or R-REVERB-7(ADSL)
*/
#define HMH_880B_FREEZE_CHDISC2 4
/** FreezePoint: O-P-TRAINING1 (VDSL-CO only).
    Freeze during Training phase when sending O-P-TRAINING 1.
    The transmit PSD is equal to the MREFPSDds communicated in field #2 of O-PRM.
*/
#define HMH_880B_FREEZE_OP_TRAINING1 5
/** FreezePoint: MEDLEY (all modes).
    O-P-MEDLEY (VDSL) and C-MEDLEY (ADSL).
    Freeze during "Channel Analysis and Exchange" phase when sending
    - CO: O-P-MEDLEY (G.FAST, VDSL) or C-MEDLEY (ADSL).
      The DMT symbol content however shall not be frozen but be randomized over
      different symbols. In case of VDSL, the transmit PSD is equal to the
      MREFPSDds communicated in field #2 of O-PRM.
    - CPE: R-P-MEDLEY (G.FAST, VDSL) or R-MEDLEY (ADSL).

    @note
    This signal is required to be used for WT-138 Hlog accuracy tests to determine
    the Hlog reference values.
*/
#define HMH_880B_FREEZE_MEDLEY 6
/** FreezePoint: Showtime TC-Sync.
    The case corresponds to normal operation with all reinit triggers disabled.
 */
#define HMH_880B_FREEZE_SHOWTIME 7
/** FreezePoint: Showtime TC-Sync with unity fine gains (gi=1).
    The case corresponds to normal operation with all reinit triggers disabled
    plus finegains disabled.
*/
#define HMH_880B_FREEZE_SHOWTIME_GI1 8


/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/** The message selects and enables one of several points during the initialization
process or in Showtime where -after a normal link start had been triggered- the modem FSM
"freezes". Freezing means the remote modem can be disconnected from the line and
near-end modem still continues transmitting the signal of the current phase. To exit
from the freeze a state transition to IDLE state has to be triggered by @ref _MSG_CMD_MODEM_FSM_STATE_SET_.
*/
typedef struct
{
   /** Freeze Points.
   Valid values at CPE are:
    - @ref HMH_880B_FREEZE_OFF (Default)
    - @ref HMH_880B_FREEZE_PERIODIC1 (VDSL/ADSL only)
    - @ref HMH_880B_FREEZE_CHDISC2   (VDSL/ADSL only)
    - @ref HMH_880B_FREEZE_MEDLEY
    - @ref HMH_880B_FREEZE_SHOWTIME
    - @ref HMH_880B_FREEZE_SHOWTIME_GI1

   Valid values at CO are:
    - @ref HMH_880B_FREEZE_OFF (Default)
    - @ref HMH_880B_FREEZE_HS_CTONES
    - @ref HMH_880B_FREEZE_C_REVERB3 (ADSL only)
    - @ref HMH_880B_FREEZE_PERIODIC1 (VDSL/ADSL only)
    - @ref HMH_880B_FREEZE_CHDISC2 (VDSL only)
    - @ref HMH_880B_FREEZE_OP_TRAINING1 (VDSL only)
    - @ref HMH_880B_FREEZE_MEDLEY
    - @ref HMH_880B_FREEZE_SHOWTIME
    - @ref HMH_880B_FREEZE_SHOWTIME_GI1
    */
   T_HMH_ParaU16 FreezePoint;
} T_HMH_CmdModemFsmFreeze;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_MODEM_FSM_FREEZE_ ACK_Modem_FSM_Freeze
 *  @{
 */

/** Message ID for ACK_Modem_FSM_Freeze. */
#define HMH_ACK_MODEM_FSM_FREEZE 0x880Bu

/** @} */


/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DBG_EXTLOG_BASE_CONFIGURE_ CMD_DBG_ExtLog_Base_Configure
 *  @{
 */

/** Message ID for CMD_DBG_ExtLog_Base_Configure.  */
#define HMH_CMD_DBG_EXTLOG_BASE_CONFIGURE 0xB3B5u

/** Message properties for CMD_DBG_ExtLog_Base_Configure. */
#define HMH_CMD_DBG_EXTLOG_BASE_CONFIGURE_EXTEND (HMH_CMD_DBG_EXTLOG_BASE_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/**  Configures the log buffer on the host controller. */
typedef struct
{
    /** Base address of the buffer on the PCIe bus */
    T_HMH_ParaU32 BaseAddr;
    /** Size of the buffer in bytes, zero means disabled */
    T_HMH_ParaU32 Size;
} T_HMH_CmdDbgExtLogBaseConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DBG_EXTLOG_BASE_CONFIGURE_ ACK_DBG_ExtLog_Base_Configure
 *  @{
 */

/** Message ID for ACK_DBG_ExtLog_Base_Configure.  */
#define HMH_ACK_DBG_EXTLOG_BASE_CONFIGURE 0xB3B5u

/** @} */

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_FAST_RTS_BLACKOUT_SET_ CMD_FAST_RTS_Blackout_Set
 *  @{
 */

/** Message ID for CMD_FAST_RTS_Blackout_Set.  */
#define HMH_CMD_FAST_RTS_BLACKOUT_SET 0x8F20u

/** Message properties for CMD_FAST_RTS_Blackout_Set.  */
#define HMH_CMD_FAST_RTS_BLACKOUT_SET_EXTEND (HMH_CMD_FAST_RTS_BLACKOUT_SET | PROP_FAST | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)


/** The message excludes tones from being used for the RMC tone set in Rx direction. */
typedef struct
{
    /** Number of tones excluded for RTS.
        - Default Value: 0D
        - Min. Value: 0D
        - Max. Value: 21D
    */
    T_HMH_ParaU16 NumTones;
    /** Excluded  RTS Tones.
    Array of Rx tones which must not be used for the RMC tone set. Array in an ordered 
    sequence with increasing tone indices.
     */
    T_HMH_ParaU16 RtsBlackoutTones[21];
} T_HMH_CmdFastRtsBlackoutSet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_FAST_RTS_BLACKOUT_SET_ ACK_FAST_RTS_Blackout_Set
 *  @{
 */

/** Message ID for ACK_FAST_RTS_Blackout_Set.  */
#define HMH_ACK_FAST_RTS_BLACKOUT_SET 0x8F20u

/** @} */



/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

#define HMH_EVT_TEST 0x0222u

/** Message properties for EVT_Memory_Watchdog.  */
#define HMH_EVT_TEST_EXTEND (HMH_EVT_TEST | PROP_VDSL | PROP_ADSL | PROP_V3_X | PROP_ALL)

/** Autonomous message for testing HMH.*/
typedef struct
{
   /** Reserved.  */
   T_HMH_ParaU16 Res0;
   T_HMH_ParaU16 Res1;
} T_HMH_Test;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PAF_HS_CONTINUE_ CMD_PAF_HS_Continue
 *  @{
 */

/** Message ID for CMD_PAF_HS_Continue. */
#define HMH_CMD_PAF_HS_CONTINUE 0x9164u

/** Message properties for CMD_PAF_HS_Continue. */
#define HMH_CMD_PAF_HS_CONTINUE_EXTEND (HMH_CMD_PAF_HS_CONTINUE | PROP_FAST | PROP_VDSL | PROP_XTU_R | PROP_V6_X | PROP_GHS_BONDING_CLR)

/** In G.HS based PAF bonding the CPE SW is involved in the G.HS process because the 
    SW maintains the used bonding registers (remote_discovery_register, 
    PME_Aggregate_Register). 
    When the CPE FW enters the dedicated modem state GHS_BONDING_CLR it waits for 
    the SW to do the indicated actions. When done, the SW applies this message 
    to provide the updated bonding register values and to trigger the FW to 
    continue the G.HS process.
 */
typedef struct
{
    /** Remote Discovery Register.
    Content of the remote_discovery_register (= "aggregation discovery code"). 
    (Registers 6.18-6.20 according to IEEE 802.3 chapter 45.2.6.8.) 
    This is a 48-bit register in the DSL(CPE) SW. 
    */
    T_HMH_PafDiscoveryCode tDiscoveryCode;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res1;
    /** PME Aggregate Register.
    Content of the PME_Aggregate_Register (= "Link partner PME aggregate data").
    (Registers 6.22, 6.23 according to IEEE 802.3). This is a 32-bit register 
    in the DSL(CPE) SW. Each line of the bonding group is represented by 1 bit.
    */
    T_HMH_ParaU32 AggregateData;
} T_HMH_CmdPafHsContinue;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PAF_HS_CONTINUE_ ACK_PAF_HS_Continue
 *  @{
 */

/** Message ID for ACK_PAF_HS_Continue. */
#define HMH_ACK_PAF_HS_CONTINUE 0x9164u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DEFECT_CONDITIONS_SET_ CMD_Defect_Conditions_Set
 *  @{
 */

/** Message ID for CMD_Defect_Conditions_Set. */
#define HMH_CMD_DEFECT_CONDITIONS_SET 0x8859u

/** Message properties for CMD_Defect_Conditions_Set. */
#define HMH_CMD_DEFECT_CONDITIONS_SET_EXTEND (HMH_CMD_DEFECT_CONDITIONS_SET | PROP_FAST | PROP_XTU_O | PROP_V6_X | PROP_IDLE)

/** Configures thresholds for defect declaration. */
typedef struct
{
    /** Low ANDEFTR Threshold DS. 
    Threshold for for declaring a downstream "landeftr" defect (LOW-ANDEFTR-THRESHOLDds). 
    (Section 7.2.4.1 of G.997.2). 
 
    - Format: in kbit/s
    - Range: 0 to 4294967295 (0 to 2^32-1 kbit/s)
    - Min. Value: 0D
    - Max. Value: FFFFFFFFH
    - Special Value: 0; No landeftr defects will be declared. 
    - Default Value: 0D
    */
    T_HMH_ParaU32 LowAndeftrThreshDs;
    /** Low ANDEFTR Threshold US. 
    Threshold for for declaring an upstream "landeftr" defect (LOW-ANDEFTR-THRESHOLDus). 
    (Section 7.2.4.1 of G.997.2). 
 
    - Format: in kbit/s
    - Range: 0 to 4294967295 (0 to 2^32-1 kbit/s)
    - Min. Value: 0D
    - Max. Value: FFFFFFFFH
    - Special Value: 0; No landeftr defects will be declared. 
    - Special Value: FFFFFFFFH; LOW-ANDEFTR-THRESHOLDus will not be transfered to CPE, 
                     (O-MSG1 field 29 not sent). CPE then assumes the CO does not yet
                     support ANDEFTR parameters introduced with G.9701 Amd 4.   
                     (for interop and test purposes)
    - Default Value: 0D

    @note
    - The US parameter is transferred to CPE with O-MSG1, field 29 (but in a different format).
    - Since 0xFFFFFFFF is a special FW value for LOW-ANDEFTR-THRESHOLDus, the DSL-API when being
      configured with it, has to map it to 0xFFFFFFFE.
   */
    T_HMH_ParaU32 LowAndeftrThreshUs;
} T_HMH_CmdDefectConditionsSet;


/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DEFECT_CONDITIONS_SET_ ACK_Defect_Conditions_Set
 *  @{
 */

/** Message ID for ACK_Defect_Conditions_Set. */
#define HMH_ACK_DEFECT_CONDITIONS_SET 0x8859u

/** @} */





/* Mark: #ifdef MTK_CO_BUILD */
/* Mark: #if defined(MTK_CPE_BUILD) */
/* Mark: #if defined(MTK_CO_BUILD) */
/* Mark: #if defined(MTK_CO_BUILD) */
/* Mark: #if 0 */
/* Mark: #if 0 */
/* Mark: #if defined(MTK_CO_BUILD) */
/* Mark: #if defined(MTK_CPE_BUILD) */
/* Mark: #if defined(MTK_CO_BUILD) */
/* Mark: #if defined(MTK_CO_BUILD) */
/* Mark: #if MTK_LF_CONFIG_UPDATE */
/* Mark: #if defined(MTK_CO_BUILD) */
/* Mark: #ifndef MTK_TARGET_DSL_API */

/* Mark: #if MTK_LF_CONFIG_UPDATE */
/* Mark: #ifndef MTK_TARGET_DSL_API */

#endif /* HMH_HOST_MESSAGES_H */
