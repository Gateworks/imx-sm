/*
 * Copyright 2026 Gateworks Corporation
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/* Includes */

#include "sm.h"
#include "fsl_mpq7930.h"

/* Local Defines */

#define MPQ7930_REG_PAGE                0x00U
#define MPQ7930_REG_CAPABILITY          0x19U
#define MPQ7930_REG_VOUT_MODE           0x20U
#define MPQ7930_REG_VOUT_COMMAND        0x21U
#define MPQ7930_REG_VOUT_SCALE_LOOP     0x29U
#define MPQ7930_REG_OUTPUT_DISCHARGE    0xA9U
#define MPQ7930_REG_FREQUENCY_DITHER    0xADU
#define MPQ7930_REG_PG_CONFIG           0xCAU
#define MPQ7930_REG_LIGHT_LOAD          0xCCU
#define MPQ7930_REG_CONFIG_CODE         0xD6U

#define MPQ7930_CAPABILITY_EXPECTED     0xC0U
#define MPQ7930_VOUT_MODE_EXPECTED      0x40U

#define MPQ7930_PG_MASK_BIT             0x02U

/* Local Functions */

static status_t MPQ7930_LPI2C_Send(LPI2C_Type *base, uint8_t deviceAddress,
    uint32_t subAddress, uint8_t subAddressSize, uint8_t *txBuff,
    uint8_t txBuffSize, uint32_t flags);
static status_t MPQ7930_LPI2C_Receive(LPI2C_Type *base, uint8_t deviceAddress,
    uint32_t subAddress, uint8_t subAddressSize, uint8_t *rxBuff,
    uint8_t rxBuffSize, uint32_t flags);

/*--------------------------------------------------------------------------*/
/* Initialize PMIC                                                          */
/*--------------------------------------------------------------------------*/
bool MPQ7930_Init(MPQ7930_Type *dev)
{
    bool rc = false;
    uint8_t cap = 0U;
    uint8_t voutMode = 0U;
    uint8_t cfgCode = 0U;

    if (dev != NULL)
    {
        /* Select page 0 before reading non-paged global registers */
        rc = MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE, 0x00U, 0xFFU);

        if (rc)
        {
            rc = MPQ7930_PmicRead(dev, MPQ7930_REG_CAPABILITY, &cap);
        }
        if (rc)
        {
            rc = MPQ7930_PmicRead(dev, MPQ7930_REG_VOUT_MODE, &voutMode);
        }
        if (rc)
        {
            rc = MPQ7930_PmicRead(dev, MPQ7930_REG_CONFIG_CODE, &cfgCode);
        }
        if (rc)
        {
            if ((cap == MPQ7930_CAPABILITY_EXPECTED) &&
                (voutMode == MPQ7930_VOUT_MODE_EXPECTED))
            {
                dev->id[0] = cap;
                dev->id[1] = voutMode;
                dev->id[2] = cfgCode;
            }
            else
            {
                rc = false;
            }
        }
    }

    return rc;
}

/*--------------------------------------------------------------------------*/
/* Get info                                                                 */
/*--------------------------------------------------------------------------*/
bool MPQ7930_PmicInfoGet(MPQ7930_Type *dev, uint8_t **info, uint8_t *len)
{
    bool rc = true;

    if ((dev == NULL) || (info == NULL) || (len == NULL))
    {
        rc = false;
    }
    else
    {
        if (dev->id[0] == 0U)
        {
            rc = MPQ7930_Init(dev);
        }

        if (rc)
        {
            *info = dev->id;
            *len = MPQ7930_ID_LEN;
        }
    }

    return rc;
}

/*--------------------------------------------------------------------------*/
/* Register write                                                           */
/*--------------------------------------------------------------------------*/
bool MPQ7930_PmicWrite(const MPQ7930_Type *dev, uint8_t regAddr, uint8_t val,
    uint8_t mask)
{
    bool rc = true;
    uint8_t data = val;

    if (dev == NULL)
    {
        rc = false;
    }
    else
    {
        /* If not updating entire register, perform a read-modify-write */
        if (mask != 0xFFU)
        {
            uint8_t rxBuf = 0U;

            rc = MPQ7930_PmicRead(dev, regAddr, &rxBuf);
            if (rc)
            {
                uint8_t maskB = (uint8_t)(~mask);

                data = (val & mask) | (rxBuf & maskB);
            }
        }

        if (rc)
        {
            rc = (MPQ7930_LPI2C_Send(dev->i2cBase, dev->devAddr, regAddr,
                1U, &data, 1U, 0U) == kStatus_Success);
        }
    }

    return rc;
}

/*--------------------------------------------------------------------------*/
/* Register read                                                            */
/*--------------------------------------------------------------------------*/
bool MPQ7930_PmicRead(const MPQ7930_Type *dev, uint8_t regAddr, uint8_t *val)
{
    bool rc = false;

    if ((dev != NULL) && (val != NULL))
    {
        rc = (MPQ7930_LPI2C_Receive(dev->i2cBase, dev->devAddr, regAddr,
            1U, val, 1U, 0U) == kStatus_Success);
    }

    return rc;
}

/*--------------------------------------------------------------------------*/
/* Configure LIGHT_LOAD (FCCM) mode                                         */
/*--------------------------------------------------------------------------*/
bool MPQ7930_LightLoadSet(const MPQ7930_Type *dev, bool fccm)
{
    bool rc = false;
    uint8_t savedPage = 0U;
    bool havePage;

    if (dev != NULL)
    {
        havePage = MPQ7930_PmicRead(dev, MPQ7930_REG_PAGE, &savedPage);
        rc = MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE, 0x00U, 0xFFU);
        if (rc)
        {
            rc = MPQ7930_PmicWrite(dev, MPQ7930_REG_LIGHT_LOAD,
                fccm ? 0x01U : 0x00U, 0xFFU);
        }
        if (havePage)
        {
            if (!MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE, savedPage, 0xFFU))
            {
                rc = false;
            }
        }
    }

    return rc;
}

/*--------------------------------------------------------------------------*/
/* Enable/disable output discharge for one rail                             */
/*--------------------------------------------------------------------------*/
bool MPQ7930_OutputDischargeSet(const MPQ7930_Type *dev, uint8_t regulator,
    bool enable)
{
    bool rc = false;
    uint8_t savedPage = 0U;
    bool havePage;

    if ((dev != NULL) && (regulator >= MPQ7930_REG_SW1) &&
        (regulator <= MPQ7930_REG_SW6))
    {
        havePage = MPQ7930_PmicRead(dev, MPQ7930_REG_PAGE, &savedPage);
        rc = MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE,
            (uint8_t)(regulator - 1U), 0xFFU);
        if (rc)
        {
            rc = MPQ7930_PmicWrite(dev, MPQ7930_REG_OUTPUT_DISCHARGE,
                enable ? 0x01U : 0x00U, 0xFFU);
        }
        if (havePage)
        {
            if (!MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE, savedPage, 0xFFU))
            {
                rc = false;
            }
        }
    }

    return rc;
}

/*--------------------------------------------------------------------------*/
/* Get programmed voltage for one rail in uV                                */
/*--------------------------------------------------------------------------*/
bool MPQ7930_VoltageGet(const MPQ7930_Type *dev, uint8_t regulator,
    uint32_t *microVolt)
{
    bool rc = false;
    uint8_t savedPage = 0U;
    uint8_t rSl = 0U;
    uint8_t cmd = 0U;
    bool havePage;

    if ((dev != NULL) && (microVolt != NULL) &&
        (regulator >= MPQ7930_REG_SW1) && (regulator <= MPQ7930_REG_SW6))
    {
        havePage = MPQ7930_PmicRead(dev, MPQ7930_REG_PAGE, &savedPage);
        rc = MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE,
            (uint8_t)(regulator - 1U), 0xFFU);
        if (rc)
        {
            rc = MPQ7930_PmicRead(dev, MPQ7930_REG_VOUT_SCALE_LOOP, &rSl);
        }
        if (rc)
        {
            rc = MPQ7930_PmicRead(dev, MPQ7930_REG_VOUT_COMMAND, &cmd);
        }
        if (rc)
        {
            uint32_t sl = ((rSl & 0x01U) != 0U) ? 2U : 1U;

            *microVolt = ((((uint32_t) cmd) * 6250U) + 206250U) * sl;
        }
        if (havePage)
        {
            if (!MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE, savedPage, 0xFFU))
            {
                rc = false;
            }
        }
    }

    return rc;
}

/*--------------------------------------------------------------------------*/
/* Configure global Frequency Spread Spectrum (FSS)                         */
/*--------------------------------------------------------------------------*/
bool MPQ7930_FssSet(const MPQ7930_Type *dev, bool enable)
{
    bool rc = false;
    uint8_t savedPage = 0U;
    bool havePage;

    if (dev != NULL)
    {
        havePage = MPQ7930_PmicRead(dev, MPQ7930_REG_PAGE, &savedPage);
        rc = MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE, 0x00U, 0xFFU);
        if (rc)
        {
            rc = MPQ7930_PmicWrite(dev, MPQ7930_REG_FREQUENCY_DITHER,
                enable ? 0x01U : 0x00U, 0xFFU);
        }
        if (havePage)
        {
            if (!MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE, savedPage, 0xFFU))
            {
                rc = false;
            }
        }
    }

    return rc;
}

/*--------------------------------------------------------------------------*/
/* Configure global FSS based on SW1-SW6 voltages                           */
/*--------------------------------------------------------------------------*/
bool MPQ7930_FssAutoConfig(const MPQ7930_Type *dev, bool *fssEnabled)
{
    bool rc = true;
    bool enableFss = true;

    if (dev == NULL)
    {
        rc = false;
    }
    else
    {
        for (uint8_t sw = MPQ7930_REG_SW1; sw <= MPQ7930_REG_SW6; sw++)
        {
            uint32_t uv = 0U;

            rc = MPQ7930_VoltageGet(dev, sw, &uv);
            if (!rc)
            {
                break;
            }
            if (uv < MPQ7930_FSS_MIN_UV)
            {
                enableFss = false;
                break;
            }
        }

        if (rc)
        {
            rc = MPQ7930_FssSet(dev, enableFss);
        }

        if (rc && (fssEnabled != NULL))
        {
            *fssEnabled = enableFss;
        }
    }

    return rc;
}

/*--------------------------------------------------------------------------*/
/* Configure PG_MASK for one rail                                           */
/*--------------------------------------------------------------------------*/
bool MPQ7930_PgMaskSet(const MPQ7930_Type *dev, uint8_t regulator, bool mask)
{
    bool rc = false;
    uint8_t savedPage = 0U;
    bool havePage;

    if ((dev != NULL) && (regulator >= MPQ7930_REG_SW1) &&
        (regulator <= MPQ7930_REG_SW6))
    {
        havePage = MPQ7930_PmicRead(dev, MPQ7930_REG_PAGE, &savedPage);
        rc = MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE,
            (uint8_t)(regulator - 1U), 0xFFU);
        if (rc)
        {
            rc = MPQ7930_PmicWrite(dev, MPQ7930_REG_PG_CONFIG,
                mask ? MPQ7930_PG_MASK_BIT : 0x00U, MPQ7930_PG_MASK_BIT);
        }
        if (havePage)
        {
            if (!MPQ7930_PmicWrite(dev, MPQ7930_REG_PAGE, savedPage, 0xFFU))
            {
                rc = false;
            }
        }
    }

    return rc;
}

/*==========================================================================*/

/*--------------------------------------------------------------------------*/
/* LPI2C port transmit                                                      */
/*--------------------------------------------------------------------------*/
static status_t MPQ7930_LPI2C_Send(LPI2C_Type *base, uint8_t deviceAddress,
    uint32_t subAddress, uint8_t subAddressSize, uint8_t *txBuff,
    uint8_t txBuffSize, uint32_t flags)
{
    lpi2c_master_transfer_t xfer;

    xfer.flags          = flags;
    xfer.slaveAddress   = deviceAddress;
    xfer.direction      = kLPI2C_Write;
    xfer.subaddress     = subAddress;
    xfer.subaddressSize = subAddressSize;
    xfer.data           = txBuff;
    xfer.dataSize       = txBuffSize;

    return LPI2C_MasterTransferBlocking(base, &xfer);
}

/*--------------------------------------------------------------------------*/
/* LPI2C port receive                                                       */
/*--------------------------------------------------------------------------*/
static status_t MPQ7930_LPI2C_Receive(LPI2C_Type *base, uint8_t deviceAddress,
    uint32_t subAddress, uint8_t subAddressSize, uint8_t *rxBuff,
    uint8_t rxBuffSize, uint32_t flags)
{
    lpi2c_master_transfer_t xfer;

    xfer.flags          = flags;
    xfer.slaveAddress   = deviceAddress;
    xfer.direction      = kLPI2C_Read;
    xfer.subaddress     = subAddress;
    xfer.subaddressSize = subAddressSize;
    xfer.data           = rxBuff;
    xfer.dataSize       = rxBuffSize;

    return LPI2C_MasterTransferBlocking(base, &xfer);
}
