/******************************************************************************

         Copyright (c) 2016 - 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/
#ifndef HMH_HOST_MESSAGES_ERROR_H
#define HMH_HOST_MESSAGES_ERROR_H


/* Mark: #ifndef MTK_TARGET_DSL_API */

/* ------------------------ */
/* Error codes for messages */
/* ------------------------ */
/** No error in parsing the message */
#define HMH_MSG_ERROR_GENERAL_NONE              0x0000u
/** Message ID unknown */
#define HMH_MSG_ERROR_GENERAL_MSGID_INVALID     0xFFFFu
/** Message ID not yet implemented message */
#define HMH_MSG_ERROR_GENERAL_NOT_IMPLEMENTED   0xFFFEu
/** Internal error */
#define HMH_MSG_ERROR_GENERAL_DEVELOPER         0xFFFDu
/* Gap 0xfffc - 0xfff5 available for later use */
/** Message cannot be serviced now because system is busy (e.g. retry later) */
#define HMH_MSG_ERROR_GENERAL_BUSY              0xFFF4u
/* Gap 0xfff3 - 0xfff1 available for later use */
/** Error message is already prepared by callback (i.e. internal ID not forwarded to host) */
#define HMH_MSG_ERROR_GENERAL_RAW               0xFFF0u

/** Message ID does not support write */
#define HMH_MSG_ERROR_ACCESS_WRITE_VIOLATION    0xFFEFu
/** Message ID does not support read */
#define HMH_MSG_ERROR_ACCESS_READ_VIOLATION     0xFFEEu
/** Message not allowed in current (DSL) link state */
#define HMH_MSG_ERROR_ACCESS_WRONG_LINKSTATE    0xFFEDu
/** Message not allowed in current (DSL) mode */
#define HMH_MSG_ERROR_ACCESS_WRONG_MODE         0xFFECu
/** Message not allowed for this channel */
#define HMH_MSG_ERROR_ACCESS_WRONG_CHANNEL      0xFFEBu


/** Offset is not valid */
#define HMH_MSG_ERROR_OFFSET_INVALID            0xFFDFu
/** Offset is not valid as it is not zero */
#define HMH_MSG_ERROR_OFFSET_NOT_ZERO           0xFFDEu
/** Offset is not 16bit aligned */
#define HMH_MSG_ERROR_OFFSET_NOT_ALIGNED16      0xFFDDu
/** Offset is not 32bit aligned */
#define HMH_MSG_ERROR_OFFSET_NOT_ALIGNED32      0xFFDCu

/** Length is not valid */
#define HMH_MSG_ERROR_LENGTH_INVALID            0xFFCFu
/** Length is too small for num read field */
#define HMH_MSG_ERROR_LENGTH_NO_NUMREAD         0xFFCEu
/** Length is not 16bit aligned */
#define HMH_MSG_ERROR_LENGTH_NOT_ALIGNED16      0xFFCDu
/** Length is not 32bit aligned */
#define HMH_MSG_ERROR_LENGTH_NOT_ALIGNED32      0xFFCCu
/** Length exceeds the mailbox size */
#define HMH_MSG_ERROR_LENGTH_OVERFLOW           0xFFCBu
/** Length exceeds the mailbox size, internal saftey check */
#define HMH_MSG_ERROR_LENGTH_CHECK              0xFFCAu
/** Length is too small for selector(+reserved) field */
#define HMH_MSG_ERROR_LENGTH_NO_SELECTOR        0xFFC9u

/** Selector is invalid */
#define HMH_MSG_ERROR_SELECTOR_INVALID          0xFFBFu
/** Selector exceeds valid range */
#define HMH_MSG_ERROR_SELECTOR_RANGE            0xFFBEu

/** Message parameter are invalid */
#define HMH_MSG_ERROR_PARAMETER_INVALID         0xFFAFu
/** Requested action failed */
#define HMH_MSG_ERROR_ACTION_FAIL               0xFFAEu



#endif /* HMH_HOST_MESSAGES_ERROR_H */
