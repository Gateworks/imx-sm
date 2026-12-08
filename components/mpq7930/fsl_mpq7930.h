/*
 * Copyright 2026 Gateworks Corporation
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef FSL_MPQ7930_H
#define FSL_MPQ7930_H

#include "fsl_lpi2c.h"

/*!
 * @addtogroup mpq7930
 * @{
 * @file
 * @brief
 *
 * Header file containing the API for the MPQ7930 PMIC.
 */

/******************************************************************************
 * Definitions
 *****************************************************************************/

/*! MPQ7930 driver version. */
#define FSL_MPQ7930_DRIVER_VERSION (MAKE_VERSION(1, 0, 0))

/*! MPQ7930 device ID length (CAPABILITY, VOUT_MODE, CONFIG_CODE). */
#define MPQ7930_ID_LEN  3U

/*! MPQ7930 device info. */
typedef struct
{
    LPI2C_Type *i2cBase;         /*!< I2C base address */
    uint8_t devAddr;             /*!< Device I2C address */
    uint8_t id[MPQ7930_ID_LEN];  /*!< Id buffer */
} MPQ7930_Type;

/*!
 * @name MPQ7930 regulators
 */
/** @{ */
#define MPQ7930_REG_SW1   1U  /*!< SW1 buck regulator */
#define MPQ7930_REG_SW2   2U  /*!< SW2 buck regulator */
#define MPQ7930_REG_SW3   3U  /*!< SW3 buck regulator */
#define MPQ7930_REG_SW4   4U  /*!< SW4 buck regulator */
#define MPQ7930_REG_SW5   5U  /*!< SW5 buck regulator */
#define MPQ7930_REG_SW6   6U  /*!< SW6 buck regulator */
/** @} */

/*! Minimum rail voltage (uV) recommended for enabling FSS (datasheet p. 33). */
#define MPQ7930_FSS_MIN_UV  800000U

/*******************************************************************************
 * API
 ******************************************************************************/

#if defined(__cplusplus)
extern "C" {
#endif

/*!
 * Initialize an MPQ7930
 *
 * Verifies CAPABILITY and VOUT_MODE and caches device info. Leaves PAGE at 0.
 *
 * @param[in,out] dev        Device info.
 *
 * @return True if successful.
 */
bool MPQ7930_Init(MPQ7930_Type *dev);

/*!
 * Get MPQ7930 info
 *
 * @param[in,out] dev      Device info.
 * @param[out]    info     Pointer to return pointer to info.
 * @param[out]    len      Number of info bytes.
 *
 * @return True if successful.
 */
bool MPQ7930_PmicInfoGet(MPQ7930_Type *dev, uint8_t **info, uint8_t *len);

/*!
 * Write an MPQ7930 register
 *
 * @param[in]     dev      Device info.
 * @param[in]     regAddr  Register address.
 * @param[in]     val      Value to write.
 * @param[in]     mask     Mask for RMW (0xFF for full byte write).
 *
 * @return True if successful.
 */
bool MPQ7930_PmicWrite(const MPQ7930_Type *dev, uint8_t regAddr, uint8_t val,
    uint8_t mask);

/*!
 * Read an MPQ7930 register
 *
 * @param[in]     dev      Device info.
 * @param[in]     regAddr  Register address.
 * @param[out]    val      Pointer to return value.
 *
 * @return True if successful.
 */
bool MPQ7930_PmicRead(const MPQ7930_Type *dev, uint8_t regAddr, uint8_t *val);

/*!
 * Configure LIGHT_LOAD (FCCM) mode (non-paged, CCh)
 *
 * @param[in]     dev      Device info.
 * @param[in]     fccm     True to enable FCCM mode.
 *
 * @return True if successful.
 */
bool MPQ7930_LightLoadSet(const MPQ7930_Type *dev, bool fccm);

/*!
 * Enable or disable internal 100-ohm output discharge for a rail (paged, A9h)
 *
 * @param[in]     dev        Device info.
 * @param[in]     regulator  Regulator index (MPQ7930_REG_SW1..SW6).
 * @param[in]     enable     True to enable output discharge.
 *
 * @return True if successful.
 */
bool MPQ7930_OutputDischargeSet(const MPQ7930_Type *dev, uint8_t regulator,
    bool enable);

/*!
 * Get programmed output voltage for a rail in microvolts
 *
 * @param[in]     dev        Device info.
 * @param[in]     regulator  Regulator index (MPQ7930_REG_SW1..SW6).
 * @param[out]    microVolt  Pointer to return output voltage in uV.
 *
 * @return True if successful.
 */
bool MPQ7930_VoltageGet(const MPQ7930_Type *dev, uint8_t regulator,
    uint32_t *microVolt);

/*!
 * Configure global Frequency Spread Spectrum (FSS) (non-paged, ADh)
 *
 * @param[in]     dev      Device info.
 * @param[in]     enable   True to enable FSS, false to disable.
 *
 * @return True if successful.
 */
bool MPQ7930_FssSet(const MPQ7930_Type *dev, bool enable);

/*!
 * Configure global FSS based on SW1-SW6 voltages
 *
 * Per datasheet p. 33, disables FSS if any channel is below 0.8V; otherwise
 * enables FSS.
 *
 * @param[in]     dev         Device info.
 * @param[out]    fssEnabled  Optional pointer returning final FSS state.
 *
 * @return True if successful.
 */
bool MPQ7930_FssAutoConfig(const MPQ7930_Type *dev, bool *fssEnabled);

/*!
 * Configure PG_MASK for a rail (paged, CAh bit 1)
 *
 * @param[in]     dev        Device info.
 * @param[in]     regulator  Regulator index (MPQ7930_REG_SW1..SW6).
 * @param[in]     mask       True to mask rail from PG pin.
 *
 * @return True if successful.
 */
bool MPQ7930_PgMaskSet(const MPQ7930_Type *dev, uint8_t regulator, bool mask);

#if defined(__cplusplus)
}
#endif /* __cplusplus */

/** @} */

#endif /* FSL_MPQ7930_H */
