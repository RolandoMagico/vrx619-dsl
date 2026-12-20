#ifndef _DRV_DSL_PMI_IOCTL_H
#define _DRV_DSL_PMI_IOCTL_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Defines for ioctl macro definitions.
*/

#if defined(LINUX)
#       if defined(__KERNEL__)
#               include <linux/ioctl.h>
#       else
#if 0
#               include <linux/ioctl.h>
#else
#include <sys/ioctl.h>
// following defines are only used for debugging purposes
// in control_pmi -> fio_pmi_dev_inst_status_get()
#define _IOC_NR(x)    (((x) >> 0) & 0xFF)
#define _IOC_TYPE(x)  (((x) >> 8) & 0xFF)
#define _IOC_SIZE(x)  (((x) >> 16) & 0x3FFF)
#define _IOC_DIR // not used at all
#endif
#       endif
#endif

#ifdef __cplusplus
extern "C"
{
#endif

/*
   On a LINUX based system the LINUX defines are used.
   For all other systems we use an implementation based on the LINUX system.
*/


#if defined(LINUX)

#define _IO_PMI		_IO
#define _IOW_PMI	_IOW
#define _IOR_PMI	_IOR
#define _IOWR_PMI	_IOWR

#define _IOC_DIR_PMI	_IOC_DIR
#define _IOC_TYPE_PMI	_IOC_TYPE
#define _IOC_NR_PMI	_IOC_NR
#define _IOC_SIZE_PMI	_IOC_SIZE

#else	/* #if defined(LINUX) */

/*
   ioctl cmd:  dir[2] size[14] type[8] nr[8]

   0000 0000 0000 0000  0000 0000 0000 0000
   |D|ioctl arg size |  |ioctl  | |ioctl  |
   |i|               |  |type   | |number |
   |r|
*/

#define _IOC_NRBITS_PMI		8
#define _IOC_TYPEBITS_PMI	8
#define _IOC_SIZEBITS_PMI	14
#define _IOC_DIRBITS_PMI	2

#define _IOC_NRMASK_PMI		((1 << _IOC_NRBITS_PMI)-1)
#define _IOC_TYPEMASK_PMI	((1 << _IOC_TYPEBITS_PMI)-1)
#define _IOC_SIZEMASK_PMI	((1 << _IOC_SIZEBITS_PMI)-1)
#define _IOC_DIRMASK_PMI	((1 << _IOC_DIRBITS_PMI)-1)

#define _IOC_NRSHIFT_PMI	0
#define _IOC_TYPESHIFT_PMI	(_IOC_NRSHIFT_PMI+_IOC_NRBITS_PMI)
#define _IOC_SIZESHIFT_PMI	(_IOC_TYPESHIFT_PMI+_IOC_TYPEBITS_PMI)
#define _IOC_DIRSHIFT_PMI	(_IOC_SIZESHIFT_PMI+_IOC_SIZEBITS_PMI)

#define _IOC_NONE_PMI	0U
#define _IOC_WRITE_PMI	1U
#define _IOC_READ_PMI	2U

#define _IOC_PMI(dir,type,nr,size) \
	(((dir)  << _IOC_DIRSHIFT_PMI) | \
	 ((type) << _IOC_TYPESHIFT_PMI) | \
	 ((nr)   << _IOC_NRSHIFT_PMI) | \
	 ((size) << _IOC_SIZESHIFT_PMI))

extern unsigned int __invalid_size_argument_for_PMI_IOC;

#if defined(__GNUC__)
#	define _IOC_TYPECHECK_PMI(t) \
		(((sizeof(t) == sizeof(t[1])) && (sizeof(t) < (1 << _IOC_SIZEBITS_PMI))) ? \
		sizeof(t) : __invalid_size_argument_for_PMI_IOC )
#else
#	define _IOC_TYPECHECK_PMI(t) (sizeof(t))
#endif


#define _IO_PMI(type,nr)	_IOC_PMI(_IOC_NONE_PMI,(type),(nr),0)
#define _IOR_PMI(type,nr,size)	_IOC_PMI(_IOC_READ_PMI,(type),(nr),(_IOC_TYPECHECK_PMI(size)))
#define _IOW_PMI(type,nr,size)	_IOC_PMI(_IOC_WRITE_PMI,(type),(nr),(_IOC_TYPECHECK_PMI(size)))
#define _IOWR_PMI(type,nr,size)	_IOC_PMI(_IOC_READ_PMI|_IOC_WRITE_PMI,(type),(nr),(_IOC_TYPECHECK_PMI(size)))

#define _IOC_DIR_PMI(nr)	(((nr) >> _IOC_DIRSHIFT_PMI) & _IOC_DIRMASK_PMI)
#define _IOC_TYPE_PMI(nr)	(((nr) >> _IOC_TYPESHIFT_PMI) & _IOC_TYPEMASK_PMI)
#define _IOC_NR_PMI(nr)		(((nr) >> _IOC_NRSHIFT_PMI) & _IOC_NRMASK_PMI)
#define _IOC_SIZE_PMI(nr)	(((nr) >> _IOC_SIZESHIFT_PMI) & _IOC_SIZEMASK_PMI)

#endif	/* #if defined(LINUX) */

#ifdef __cplusplus
/* extern "C" */
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_IOCTL_H */


