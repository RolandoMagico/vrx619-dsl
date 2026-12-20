#ifndef _DRV_DSL_PMI_LINUX_H
#define _DRV_DSL_PMI_LINUX_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Linux - interface
*/

#if defined(LINUX) && defined(__KERNEL__)

#ifdef __cplusplus
extern "C"
{
#endif

/* Linux Includes*/
#include <linux/kernel.h>

#ifdef MODULE
#include <linux/module.h>
#endif

#include <linux/sched.h>
#include <linux/interrupt.h>

/* Linux Interrupt Service Routine (LINUX Kernel >= 2.6) */
typedef irqreturn_t (*pmi_isr_f)(int, void *);
/* free_irq() function type */
typedef void (*pmi_free_irq_f)(unsigned int irq_num, void *devid);
/* request_irq() function type */
typedef int (*pmi_request_irq_f)(unsigned int irq_num, pmi_isr_f isr_fct, unsigned long flags, const char *p_dev_name, void *p_devid);
/* int_enable() function type */
typedef void (*pmi_int_enable_f)(int irq_num);
/* int_disable() function type */
typedef void (*pmi_int_disable_f)(int irq_num);

#ifdef __cplusplus
}
#endif

#endif   /* #if defined(LINUX) && defined(__KERNEL__) */
#endif   /* _DRV_DSL_PMI_LINUX_H */

