/*
** ###################################################################
**
** Copyright 2025 Gateworks Corporation
**
** Redistribution and use in source and binary forms, with or without modification,
** are permitted provided that the following conditions are met:
**
** o Redistributions of source code must retain the above copyright notice, this list
**   of conditions and the following disclaimer.
**
** o Redistributions in binary form must reproduce the above copyright notice, this
**   list of conditions and the following disclaimer in the documentation and/or
**   other materials provided with the distribution.
**
** o Neither the name of the copyright holder nor the names of its
**   contributors may be used to endorse or promote products derived from this
**   software without specific prior written permission.
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
** ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
** WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
** ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
** (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
** LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
** ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
** SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
**
**
** ###################################################################
*/

/* Includes */

#include "sm.h"
#include "brd_sm.h"
#include "lmm.h"

/* external functions */

/*--------------------------------------------------------------------------*/
/* Write RTC raw data                                                       */
/*--------------------------------------------------------------------------*/
int32_t BRD_SM_BbmRtcWrite(uint32_t addr, uint32_t numVal,
    const uint32_t *val)
{
    int32_t status = SM_ERR_SUCCESS;

    /* Check read size */
    if (numVal > 24U)
    {
        status = SM_ERR_INVALID_PARAMETERS;
    }

    /* Return status */
    return status;
}

/*--------------------------------------------------------------------------*/
/* Read RTC raw data                                                        */
/*--------------------------------------------------------------------------*/
int32_t BRD_SM_BbmRtcRead(uint32_t addr, uint32_t numVal, uint32_t *val)
{
    int32_t status = SM_ERR_SUCCESS;

    /* Check read size */
    if (numVal > 24U)
    {
        status = SM_ERR_INVALID_PARAMETERS;
    }

    /* Return status */
    return status;
}

/*--------------------------------------------------------------------------*/
/* Return RTC name                                                          */
/*--------------------------------------------------------------------------*/
int32_t BRD_SM_BbmRtcNameGet(uint32_t rtcId, string *rtcNameAddr,
    int32_t *len)
{
    int32_t status = SM_ERR_SUCCESS;

    if (rtcId < DEV_SM_NUM_RTC)
    {
        status = DEV_SM_BbmRtcNameGet(rtcId, rtcNameAddr, len);
    }

    /* Return status */
    return status;
}

/*--------------------------------------------------------------------------*/
/* Return RTC info                                                          */
/*--------------------------------------------------------------------------*/
int32_t BRD_SM_BbmRtcDescribe(uint32_t rtcId, uint32_t *secWidth,
    uint32_t *tickWidth, uint32_t *ticksPerSec)
{
    int32_t status = SM_ERR_SUCCESS;

    if (rtcId < DEV_SM_NUM_RTC)
    {
        status = DEV_SM_BbmRtcDescribe(rtcId, secWidth, tickWidth,
            ticksPerSec);
    }

    /* Return status */
    return status;
}

/*--------------------------------------------------------------------------*/
/* Set RTC time                                                             */
/*--------------------------------------------------------------------------*/
int32_t BRD_SM_BbmRtcTimeSet(uint32_t rtcId, uint64_t val, bool ticks)
{
    int32_t status = SM_ERR_SUCCESS;

    if (rtcId < DEV_SM_NUM_RTC)
    {
        status = DEV_SM_BbmRtcTimeSet(rtcId, val, ticks);
    }

    /* Return status */
    return status;
}

/*--------------------------------------------------------------------------*/
/* Get RTC time                                                             */
/*--------------------------------------------------------------------------*/
int32_t BRD_SM_BbmRtcTimeGet(uint32_t rtcId, uint64_t *val, bool ticks)
{
    int32_t status = SM_ERR_SUCCESS;

    if (rtcId < DEV_SM_NUM_RTC)
    {
        status = DEV_SM_BbmRtcTimeGet(rtcId, val, ticks);
    }

    /* Return status */
    return status;
}

/*--------------------------------------------------------------------------*/
/* Get BBM RTC state                                                        */
/*--------------------------------------------------------------------------*/
int32_t BRD_SM_BbmRtcStateGet(uint32_t rtcId, uint32_t *state)
{
    int32_t status = SM_ERR_SUCCESS;

    if (rtcId < DEV_SM_NUM_RTC)
    {
        status = DEV_SM_BbmRtcStateGet(rtcId, state);
    }

    /* Return status */
    return status;
}

/*--------------------------------------------------------------------------*/
/* Set RTC alarm                                                            */
/*--------------------------------------------------------------------------*/
int32_t BRD_SM_BbmRtcAlarmSet(uint32_t rtcId, bool enable, uint64_t val)
{
    int32_t status = SM_ERR_SUCCESS;

    if (rtcId < DEV_SM_NUM_RTC)
    {
        status = DEV_SM_BbmRtcAlarmSet(rtcId, enable, val);
    }

    /* Return status */
    return status;
}
