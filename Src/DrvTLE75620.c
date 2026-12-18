
/**
 * @file        DrvTLE75620.c
 * @brief       TLE75620 register access and output-control implementation.
 * @author      Amit D
 * @date        2026-12-18
 *
 * @details
 * This module provides the software interface for accessing TLE75620
 * registers through the ECAL SPI interface. It supports 8-bit and 10-bit
 * register read/write operations, device initialization and output control.
 *
 * @note
 * Demonstration implementation. Verify all SPI frame formats, response
 * pipeline rules, diagnostic masks and register definitions against the
 * exact device datasheet before connecting real hardware.
 *
 * @warning
 * TLE75620_SetOutput() writes the complete output register value.
 * Enabling one channel may therefore disable other channels.
 */

/* ============================================================================
 * Includes
 * ========================================================================== */

#include <stddef.h>
#include "DrvTLE75620.h"
#include "ECAL_SPI.h"

/* ============================================================================
 * Private data
 * ========================================================================== */

/**
 * @brief TLE75620 initialization status.
 *
 * @details
 * Set to 1U after successful device initialization.
 * Reset to 0U whenever initialization is started or fails.
 *
 * @note
 * This variable is not protected against concurrent access.
 */
static uint8_t s_bTLE75620Initialized = 0U;

/* ============================================================================
 * Private functions
 * ========================================================================== */

/**
 * @brief Converts ECAL SPI status into TLE75620 driver status.
 *
 * @param[in] eSpiStatus ECAL SPI operation status.
 *
 * @return DrvTLE75620_StatusType
 *         DRV_TLE75620_OK             SPI operation successful.
 *         DRV_TLE75620_INVALID_PARAM  Invalid SPI parameter.
 *         DRV_TLE75620_NOT_INITIALIZED SPI interface not initialized.
 *         DRV_TLE75620_SPI_ERROR      SPI communication failure.
 *
 * @details
 * Maps the lower-layer ECAL SPI return status to the driver-level
 * status enumeration.
 */
static DrvTLE75620_StatusType TLE75620_MapSpiStatus(
    ECAL_SPI_StatusType eSpiStatus)
{
    switch (eSpiStatus)
    {
        case ECAL_SPI_OK:
            return DRV_TLE75620_OK;

        case ECAL_SPI_INVALID_PARAM:
            return DRV_TLE75620_INVALID_PARAM;

        case ECAL_SPI_NOT_INITIALIZED:
            return DRV_TLE75620_NOT_INITIALIZED;

        case ECAL_SPI_TIMEOUT:
        case ECAL_SPI_ERROR:
        default:
            return DRV_TLE75620_SPI_ERROR;
    }
}

/* ============================================================================
 * Public functions
 * ========================================================================== */

/**
 * @brief Prepares a 16-bit SPI command frame.
 *
 * @param[in]  enOpType  Register operation type (READ or WRITE).
 * @param[in]  enRegSize Register access size (8-bit or 10-bit).
 * @param[in]  u8Addr0   Register address field 0.
 * @param[in]  u8Addr1   Register address field 1.
 * @param[in]  u16Data   Data value to be written.
 * @param[out] pu16Frame Pointer to the generated SPI frame.
 *
 * @return DrvTLE75620_StatusType
 *         DRV_TLE75620_OK            Frame generated successfully.
 *         DRV_TLE75620_INVALID_PARAM Invalid input parameter.
 *
 * @details
 * Validates the operation type, register size, address fields and
 * data range before constructing the 16-bit SPI command.
 *
 * For read operations, the read command suffix is inserted.
 * For write operations, the supplied data is inserted into the frame.
 *
 * @note
 * The command bit positions and suffix must be verified against
 * the exact TLE75620 datasheet.
 */
DrvTLE75620_StatusType TLE75620_PrepareCommand(
    TLE75620_OpType enOpType,
    TLE75620_RegSizeType enRegSize,
    uint8_t u8Addr0,
    uint8_t u8Addr1,
    uint16_t u16Data,
    uint16_t *pu16Frame)
{
    uint16_t u16SpiFrame = 0U;

    /* Validate pointers, enumerations and primary address range. */
    if ((pu16Frame == NULL) ||
        ((enOpType != TLE75620_OP_READ) && (enOpType != TLE75620_OP_WRITE)) ||
        ((enRegSize != TLE75620_REG_8BIT) && (enRegSize != TLE75620_REG_10BIT)) ||
        (u8Addr0 > 0x0FU))
    {
        return DRV_TLE75620_INVALID_PARAM;
    }

    /* Initialize output parameter before further processing. */
    *pu16Frame = 0U;

    /* Validate address and data ranges according to register size. */
    if (((enRegSize == TLE75620_REG_8BIT) &&
         ((u8Addr1 > 0x03U) ||
          ((enOpType == TLE75620_OP_WRITE) && (u16Data > TLE75620_DATA_8BIT_MASK)))) ||
        ((enRegSize == TLE75620_REG_10BIT) &&
         ((u8Addr1 != 0U) ||
          ((enOpType == TLE75620_OP_WRITE) && (u16Data > TLE75620_DATA_10BIT_MASK)))))
    {
        return DRV_TLE75620_INVALID_PARAM;
    }

    /* Insert the operation command field. */
    u16SpiFrame = (enOpType == TLE75620_OP_READ) ?
                  TLE75620_OP_READ_MASK : TLE75620_OP_WRITE_MASK;

    /* Insert address field 0. */
    u16SpiFrame |= (uint16_t)(((uint16_t)u8Addr0 << 10U) & TLE75620_ADDR0_MASK);

    if (enRegSize == TLE75620_REG_8BIT)
    {
        /* Insert address field 1 for 8-bit register access. */
        u16SpiFrame |= (uint16_t)(((uint16_t)u8Addr1 << 8U) & TLE75620_ADDR1_MASK);

        /* Insert write data or read command suffix. */
        u16SpiFrame |= (enOpType == TLE75620_OP_WRITE) ?
                       (uint16_t)(u16Data & TLE75620_DATA_8BIT_MASK) :
                       TLE75620_READ_CMD_SUFFIX;
    }
    else
    {
        /* Insert 10-bit write data or read command suffix. */
        u16SpiFrame |= (enOpType == TLE75620_OP_WRITE) ?
                       (uint16_t)(u16Data & TLE75620_DATA_10BIT_MASK) :
                       TLE75620_READ_CMD_SUFFIX;
    }

    /* Return the generated SPI command frame. */
    *pu16Frame = u16SpiFrame;

    return DRV_TLE75620_OK;
}

/**
 * @brief Initializes the TLE75620 device interface.
 *
 * @return DrvTLE75620_StatusType
 *         DRV_TLE75620_OK         Initialization successful.
 *         DRV_TLE75620_SPI_ERROR  SPI communication or diagnostic failure.
 *         Other driver status values may be returned by the SPI layer.
 *
 * @details
 * Initializes the ECAL SPI interface and performs the configured
 * diagnostic communication sequence.
 *
 * The initialization flag is set only after successful completion
 * of the SPI and diagnostic checks.
 *
 * @note
 * Diagnostic command sequence and response validation are demonstration
 * assumptions and must be verified against the device datasheet.
 */
DrvTLE75620_StatusType TLE75620_Init(void)
{
    uint16_t u16DummyRxFrame = 0U;
    uint16_t u16DiagFrame = 0U;
    ECAL_SPI_StatusType eSpiStatus;

    /* Clear initialization status before starting initialization. */
    s_bTLE75620Initialized = 0U;

    /* Initialize the lower-layer SPI interface. */
    eSpiStatus = ECAL_SPI_Init();
    if (eSpiStatus != ECAL_SPI_OK)
    {
        return TLE75620_MapSpiStatus(eSpiStatus);
    }

    /* Send the first diagnostic command and discard its response. */
    eSpiStatus = ECAL_SPI_TransmitReceive16(TLE75620_DIAG_CMD, &u16DummyRxFrame);
    if (eSpiStatus != ECAL_SPI_OK)
    {
        return TLE75620_MapSpiStatus(eSpiStatus);
    }

    /* Send the second diagnostic command and capture its response. */
    eSpiStatus = ECAL_SPI_TransmitReceive16(TLE75620_DIAG_CMD, &u16DiagFrame);
    if (eSpiStatus != ECAL_SPI_OK)
    {
        return TLE75620_MapSpiStatus(eSpiStatus);
    }

    /* Validate the diagnostic response using demonstration masks. */
    if (((u16DiagFrame & TLE75620_DIAG_FRAME_MASK) != 0U) ||
        ((u16DiagFrame & TLE75620_DIAG_TER_MASK) != 0U))
    {
        return DRV_TLE75620_SPI_ERROR;
    }

    /* Mark the device interface as initialized. */
    s_bTLE75620Initialized = 1U;

    return DRV_TLE75620_OK;
}

/**
 * @brief Writes a 10-bit value to a TLE75620 register.
 *
 * @param[in]  u8Address0 Register address field 0.
 * @param[in]  u16Data    10-bit data value to be written.
 * @param[out] pu16ResData Pointer to the received SPI response frame.
 *
 * @return DrvTLE75620_StatusType
 *         DRV_TLE75620_OK            Write operation successful.
 *         DRV_TLE75620_INVALID_PARAM Invalid input parameter.
 *         DRV_TLE75620_SPI_ERROR     SPI communication failure.
 *
 * @details
 * Generates a 10-bit write command and transmits it through the
 * ECAL SPI interface. The simultaneously received SPI frame is
 * returned through pu16ResData.
 */
DrvTLE75620_StatusType TLE75620_Write10Bit(
    uint8_t u8Address0,
    uint16_t u16Data,
    uint16_t *pu16ResData)
{
    uint16_t u16ReqFrame = 0U;
    uint16_t u16RxFrame = 0U;
    ECAL_SPI_StatusType eSpiStatus;
    DrvTLE75620_StatusType eDrvStatus;

    /* Validate the response pointer and initialize the output. */
    if (pu16ResData == NULL)
    {
        return DRV_TLE75620_INVALID_PARAM;
    }
    *pu16ResData = 0U;

    /* Generate the 10-bit write command frame. */
    eDrvStatus = TLE75620_PrepareCommand(TLE75620_OP_WRITE, TLE75620_REG_10BIT,
                                         u8Address0, 0U, u16Data, &u16ReqFrame);
    if (eDrvStatus != DRV_TLE75620_OK)
    {
        return eDrvStatus;
    }

    /* Transmit the command and receive the SPI response. */
    eSpiStatus = ECAL_SPI_TransmitReceive16(u16ReqFrame, &u16RxFrame);
    if (eSpiStatus != ECAL_SPI_OK)
    {
        return TLE75620_MapSpiStatus(eSpiStatus);
    }

    /* Return the received SPI frame to the caller. */
    *pu16ResData = u16RxFrame;

    return DRV_TLE75620_OK;
}

/**
 * @brief Writes an 8-bit value to a TLE75620 register.
 *
 * @param[in]  u8Address0 Register address field 0.
 * @param[in]  u8Address1 Register address field 1.
 * @param[in]  u8Data     8-bit data value to be written.
 * @param[out] pu16ResData Pointer to the received SPI response frame.
 *
 * @return DrvTLE75620_StatusType
 *         DRV_TLE75620_OK            Write operation successful.
 *         DRV_TLE75620_INVALID_PARAM Invalid input parameter.
 *         DRV_TLE75620_SPI_ERROR     SPI communication failure.
 *
 * @details
 * Generates an 8-bit write command and transmits it through the
 * ECAL SPI interface. The simultaneously received SPI frame is
 * returned through pu16ResData.
 */
DrvTLE75620_StatusType TLE75620_Write8Bit(
    uint8_t u8Address0,
    uint8_t u8Address1,
    uint8_t u8Data,
    uint16_t *pu16ResData)
{
    uint16_t u16ReqFrame = 0U;
    uint16_t u16RxFrame = 0U;
    ECAL_SPI_StatusType eSpiStatus;
    DrvTLE75620_StatusType eDrvStatus;

    /* Validate the response pointer and initialize the output. */
    if (pu16ResData == NULL)
    {
        return DRV_TLE75620_INVALID_PARAM;
    }
    *pu16ResData = 0U;

    /* Generate the 8-bit write command frame. */
    eDrvStatus = TLE75620_PrepareCommand(TLE75620_OP_WRITE, TLE75620_REG_8BIT,
                                         u8Address0, u8Address1, (uint16_t)u8Data,
                                         &u16ReqFrame);
    if (eDrvStatus != DRV_TLE75620_OK)
    {
        return eDrvStatus;
    }

    /* Transmit the command and receive the SPI response. */
    eSpiStatus = ECAL_SPI_TransmitReceive16(u16ReqFrame, &u16RxFrame);
    if (eSpiStatus != ECAL_SPI_OK)
    {
        return TLE75620_MapSpiStatus(eSpiStatus);
    }

    /* Return the received SPI frame to the caller. */
    *pu16ResData = u16RxFrame;

    return DRV_TLE75620_OK;
}

/**
 * @brief Reads an 8-bit value from a TLE75620 register.
 *
 * @param[in]  u8Address0 Register address field 0.
 * @param[in]  u8Address1 Register address field 1.
 * @param[out] pu8Data    Pointer to the returned register value.
 *
 * @return DrvTLE75620_StatusType
 *         DRV_TLE75620_OK            Read operation successful.
 *         DRV_TLE75620_INVALID_PARAM Invalid input parameter.
 *         DRV_TLE75620_SPI_ERROR     SPI communication or response failure.
 *
 * @details
 * Sends the register read command followed by the configured pipeline
 * command to retrieve the response. The returned frame header is checked
 * before extracting the 8-bit register data.
 *
 * @note
 * Response pipeline and header validation must be verified against
 * the exact device datasheet.
 */
DrvTLE75620_StatusType TLE75620_Read8Bit(
    uint8_t u8Address0,
    uint8_t u8Address1,
    uint8_t *pu8Data)
{
    uint16_t u16ReqFrame = 0U;
    uint16_t u16DummyRxFrame = 0U;
    uint16_t u16RxFrame = 0U;
    uint16_t u16ExpectedHeader;
    ECAL_SPI_StatusType eSpiStatus;
    DrvTLE75620_StatusType eDrvStatus;

    /* Validate the data pointer and initialize the output. */
    if (pu8Data == NULL)
    {
        return DRV_TLE75620_INVALID_PARAM;
    }
    *pu8Data = 0U;

    /* Generate the 8-bit read command frame. */
    eDrvStatus = TLE75620_PrepareCommand(TLE75620_OP_READ, TLE75620_REG_8BIT,
                                         u8Address0, u8Address1, 0U, &u16ReqFrame);
    if (eDrvStatus != DRV_TLE75620_OK)
    {
        return eDrvStatus;
    }

    /* Send the read command and discard the initial response. */
    eSpiStatus = ECAL_SPI_TransmitReceive16(u16ReqFrame, &u16DummyRxFrame);
    if (eSpiStatus != ECAL_SPI_OK)
    {
        return TLE75620_MapSpiStatus(eSpiStatus);
    }

    /* Send the pipeline command and capture the register response. */
    eSpiStatus = ECAL_SPI_TransmitReceive16(TLE75620_DIAG_CMD, &u16RxFrame);
    if (eSpiStatus != ECAL_SPI_OK)
    {
        return TLE75620_MapSpiStatus(eSpiStatus);
    }

    /* Construct the expected response header. */
    u16ExpectedHeader = (uint16_t)(0x8000U |
                                   ((uint16_t)u8Address0 << 10U) |
                                   ((uint16_t)u8Address1 << 8U));

    /* Verify the response header before extracting register data. */
    if ((u16RxFrame & 0xFF00U) != u16ExpectedHeader)
    {
        return DRV_TLE75620_SPI_ERROR;
    }

    /* Extract the 8-bit register value from the received frame. */
    *pu8Data = (uint8_t)(u16RxFrame & 0x00FFU);

    return DRV_TLE75620_OK;
}

/**
 * @brief Reads a 10-bit value from a TLE75620 register.
 *
 * @param[in]  u8Address0 Register address field 0.
 * @param[out] pu16Data   Pointer to the returned register value.
 *
 * @return DrvTLE75620_StatusType
 *         DRV_TLE75620_OK            Read operation successful.
 *         DRV_TLE75620_INVALID_PARAM Invalid input parameter.
 *         DRV_TLE75620_SPI_ERROR     SPI communication or response failure.
 *
 * @details
 * Sends the register read command followed by the configured pipeline
 * command to retrieve the response. The returned frame header is checked
 * before extracting the 10-bit register data.
 *
 * @note
 * Response pipeline and header validation must be verified against
 * the exact device datasheet.
 */
DrvTLE75620_StatusType TLE75620_Read10Bit(
    uint8_t u8Address0,
    uint16_t *pu16Data)
{
    uint16_t u16ReqFrame = 0U;
    uint16_t u16DummyRxFrame = 0U;
    uint16_t u16RxFrame = 0U;
    uint16_t u16ExpectedHeader;
    ECAL_SPI_StatusType eSpiStatus;
    DrvTLE75620_StatusType eDrvStatus;

    /* Validate the data pointer and initialize the output. */
    if (pu16Data == NULL)
    {
        return DRV_TLE75620_INVALID_PARAM;
    }
    *pu16Data = 0U;

    /* Generate the 10-bit read command frame. */
    eDrvStatus = TLE75620_PrepareCommand(TLE75620_OP_READ, TLE75620_REG_10BIT,
                                         u8Address0, 0U, 0U, &u16ReqFrame);
    if (eDrvStatus != DRV_TLE75620_OK)
    {
        return eDrvStatus;
    }

    /* Send the read command and discard the initial response. */
    eSpiStatus = ECAL_SPI_TransmitReceive16(u16ReqFrame, &u16DummyRxFrame);
    if (eSpiStatus != ECAL_SPI_OK)
    {
        return TLE75620_MapSpiStatus(eSpiStatus);
    }

    /* Send the pipeline command and capture the register response. */
    eSpiStatus = ECAL_SPI_TransmitReceive16(TLE75620_DIAG_CMD, &u16RxFrame);
    if (eSpiStatus != ECAL_SPI_OK)
    {
        return TLE75620_MapSpiStatus(eSpiStatus);
    }

    /* Construct the expected response header. */
    u16ExpectedHeader = (uint16_t)(0x8000U | ((uint16_t)u8Address0 << 10U));

    /* Verify the response header before extracting register data. */
    if ((u16RxFrame & 0xFC00U) != u16ExpectedHeader)
    {
        return DRV_TLE75620_SPI_ERROR;
    }

    /* Extract the 10-bit register value from the received frame. */
    *pu16Data = (uint16_t)(u16RxFrame & TLE75620_DATA_10BIT_MASK);

    return DRV_TLE75620_OK;
}

/**
 * @brief Controls the state of a selected TLE75620 output channel.
 *
 * @param[in] enOutputChannel Output channel selection mask.
 * @param[in] enState         Requested output state.
 *
 * @return DrvTLE75620_StatusType
 *         DRV_TLE75620_OK             Output command transmitted successfully.
 *         DRV_TLE75620_NOT_INITIALIZED Device interface not initialized.
 *         DRV_TLE75620_INVALID_PARAM  Invalid channel or output state.
 *         Other driver status values may be returned by the write function.
 *
 * @details
 * Validates the requested output channel and state, then writes the
 * selected channel mask or zero to the output control register.
 *
 * @warning
 * This implementation writes the complete output register value.
 * It does not preserve the state of other output channels.
 * Use a verified read-modify-write sequence or a synchronized shadow
 * register if independent channel control is required.
 */
DrvTLE75620_StatusType TLE75620_SetOutput(
    TLE75620_OutputChannelType enOutputChannel,
    TLE75620_OutputStateType enState)
{
    uint16_t u16RxData = 0U;
    uint8_t u8OutputData = 0U;

    /* Validate initialization state, output channel and requested state. */
    if ((s_bTLE75620Initialized == 0U) ||
        ((enOutputChannel == 0) ||
         (((uint16_t)enOutputChannel & (uint16_t)(~TLE75620_OUT_VALID_MASK)) != 0U)) ||
        ((enState != TLE75620_OUTPUT_ENABLE) &&
         (enState != TLE75620_OUTPUT_DISABLE)))
    {
        return (s_bTLE75620Initialized == 0U) ?
               DRV_TLE75620_NOT_INITIALIZED : DRV_TLE75620_INVALID_PARAM;
    }

    /* Prepare the output register value for the requested state. */
    if (enState == TLE75620_OUTPUT_ENABLE)
    {
        u8OutputData = (uint8_t)enOutputChannel;
    }

    /* Write the selected output value to the device output register. */
    return TLE75620_Write8Bit(TLE75620_OUT_ADDR0, TLE75620_OUT_ADDR1,
                              u8OutputData, &u16RxData);
}
