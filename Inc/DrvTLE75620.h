/**
 * @file        DrvTLE75620.h
 * @brief       Public driver interface for the Infineon TLE75620 device.
 *
 * @author      Amit D
 * @date        2026-12-18
 *
 * @details
 *              Declares driver status types, output-channel definitions,
 *              output-control states, initialization and register-access
 *              APIs for the TLE75620 device.
 *
 *              The driver communicates with the device through the ECAL
 *              SPI interface using 16-bit SPI frames. Command encoding,
 *              response handling and device-specific operations are
 *              implemented in DrvTLE75620.c.
 *
 * @note        Initialize MCU peripherals using SYSCFG_DL_init() before
 *              calling TLE75620_Init().
 * @note        Verify register addresses, output mapping and SPI protocol
 *              against the applicable datasheet revision.
 * @note        MISRA-oriented implementation requires project-level
 *              static analysis to establish compliance.
 */

#ifndef DRV_TLE75620_H
#define DRV_TLE75620_H

/*============================================================================*/
/* Includes                                                                   */
/*============================================================================*/
#include <stdint.h>

/*============================================================================*/
/* Driver Version                                                             */
/*============================================================================*/
#define TLE75620_DRIVER_VERSION_MAJOR    (1U)
#define TLE75620_DRIVER_VERSION_MINOR    (0U)

/*============================================================================*/
/* Driver Return Status                                                       */
/*============================================================================*/
typedef enum
{
    DRV_TLE75620_OK = 0,
    DRV_TLE75620_SPI_ERROR,
    DRV_TLE75620_INVALID_PARAM,
    DRV_TLE75620_NOT_INITIALIZED,
    DRV_TLE75620_DEVICE_FAULT
} DrvTLE75620_StatusType;

/*============================================================================*/
/* Output Channel Selection                                                   */
/*============================================================================*/
typedef enum
{
    TLE75620_OUT_TSL_FR  = 0x80,
    TLE75620_OUT_TSL_FL  = 0x40,
    TLE75620_OUT_TSL_RR  = 0x20,
    TLE75620_OUT_TSL_RL  = 0x10,
    TLE75620_OUT_LICENSE = 0x08,
    TLE75620_OUT_TAIL    = 0x04,
    TLE75620_OUT_STOP    = 0x02
} TLE75620_OutputChannelType;

/*============================================================================*/
/* Output Control State                                                       */
/*============================================================================*/
typedef enum
{
    TLE75620_OUTPUT_DISABLE = 0,
    TLE75620_OUTPUT_ENABLE
} TLE75620_OutputStateType;

/*============================================================================*/
/* Low-Level Driver APIs                                                      */
/*============================================================================*/

/**
 * @brief       Writes data to an 8-bit register.
 * @param[in]   u8Address0 Register address field 0.
 * @param[in]   u8Address1 Register address field 1.
 * @param[in]   u8Data Data to be written.
 * @param[out]  pu16ResData Received SPI response.
 * @return      Driver execution status.
 */
DrvTLE75620_StatusType TLE75620_Write8Bit(uint8_t u8Address0, uint8_t u8Address1, uint8_t u8Data, uint16_t *pu16ResData);

/**
 * @brief       Writes data to a 10-bit register.
 * @param[in]   u8Address0 Register address.
 * @param[in]   u16Data Data to be written.
 * @param[out]  pu16ResData Received SPI response.
 * @return      Driver execution status.
 */
DrvTLE75620_StatusType TLE75620_Write10Bit(uint8_t u8Address0, uint16_t u16Data, uint16_t *pu16ResData);

/**
 * @brief       Reads data from an 8-bit register.
 * @param[in]   u8Address0 Register address field 0.
 * @param[in]   u8Address1 Register address field 1.
 * @param[out]  pu8Data Read register data.
 * @return      Driver execution status.
 */
DrvTLE75620_StatusType TLE75620_Read8Bit(uint8_t u8Address0, uint8_t u8Address1, uint8_t *pu8Data);

/**
 * @brief       Reads data from a 10-bit register.
 * @param[in]   u8Address0 Register address.
 * @param[out]  pu16Data Read register data.
 * @return      Driver execution status.
 */
DrvTLE75620_StatusType TLE75620_Read10Bit(uint8_t u8Address0, uint16_t *pu16Data);

/*============================================================================*/
/* High-Level Driver APIs                                                     */
/*============================================================================*/

/**
 * @brief       Initializes the TLE75620 device driver.
 * @return      Driver execution status.
 */
DrvTLE75620_StatusType TLE75620_Init(void);

/**
 * @brief       Enables or disables the selected output channel.
 * @param[in]   enOutputChannel Output channel selection.
 * @param[in]   enState Requested output state.
 * @return      Driver execution status.
 */
DrvTLE75620_StatusType TLE75620_SetOutput(TLE75620_OutputChannelType enOutputChannel, TLE75620_OutputStateType enState);

#endif /* DRV_TLE75620_H */
```
