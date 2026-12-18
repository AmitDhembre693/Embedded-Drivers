
/**
 * @file        TestMain.c
 * @brief       TLE75620 hardware SPI test application.
 * @author      Amit D
 * @date        2026-12-18
 *
 * @details
 * Tests TLE75620 initialization, register read/write operations
 * and output control using the actual ECAL SPI interface.
 *
 * @note
 * Initialize MCU peripherals using SYSCFG_DL_init() before
 * executing this application.
 *
 * @warning
 * Perform output-control tests only when the connected hardware
 * and loads are in a safe test condition.
 */

#include <stdint.h>
#include <stdio.h>

#include "ti_msp_dl_config.h"
#include "DrvTLE75620.h"
#include "ECAL_SPI.h"

/*============================================================================*/
/* Private variables                                                          */
/*============================================================================*/

static uint32_t s_u32PassedTests = 0U;
static uint32_t s_u32FailedTests = 0U;

/*============================================================================*/
/* Private test functions                                                     */
/*============================================================================*/

/**
 * @brief Records the result of a test operation.
 *
 * @param[in] bCondition Test condition result.
 * @param[in] pcTestName Test description.
 */
static void Test_Check(uint8_t bCondition, const char *pcTestName)
{
    if (bCondition != 0U)
    {
        s_u32PassedTests++;
        (void)printf("PASS: %s\n", pcTestName);
    }
    else
    {
        s_u32FailedTests++;
        (void)printf("FAIL: %s\n", pcTestName);
    }
}

/**
 * @brief Tests ECAL SPI initialization.
 */
static void Test_SPIInitialization(void)
{
    ECAL_SPI_StatusType eSpiStatus;

    eSpiStatus = ECAL_SPI_Init();

    Test_Check((uint8_t)(eSpiStatus == ECAL_SPI_OK),
               "ECAL SPI initialization");
}

/**
 * @brief Tests TLE75620 device initialization.
 */
static void Test_DeviceInitialization(void)
{
    DrvTLE75620_StatusType eStatus;

    eStatus = TLE75620_Init();

    Test_Check((uint8_t)(eStatus == DRV_TLE75620_OK),
               "TLE75620 device initialization");
}

/**
 * @brief Tests 8-bit register write.
 */
static void Test_Write8Bit(void)
{
    uint16_t u16Response = 0U;
    DrvTLE75620_StatusType eStatus;

    eStatus = TLE75620_Write8Bit(0U, 0U, 0x5AU, &u16Response);

    Test_Check((uint8_t)(eStatus == DRV_TLE75620_OK),
               "8-bit register write");

    (void)printf("SPI response: 0x%04X\n", (unsigned int)u16Response);
}

/**
 * @brief Tests 10-bit register write.
 */
static void Test_Write10Bit(void)
{
    uint16_t u16Response = 0U;
    DrvTLE75620_StatusType eStatus;

    eStatus = TLE75620_Write10Bit(0U, 0x02AAU, &u16Response);

    Test_Check((uint8_t)(eStatus == DRV_TLE75620_OK),
               "10-bit register write");

    (void)printf("SPI response: 0x%04X\n", (unsigned int)u16Response);
}

/**
 * @brief Tests 8-bit register read.
 */
static void Test_Read8Bit(void)
{
    uint8_t u8Data = 0U;
    DrvTLE75620_StatusType eStatus;

    eStatus = TLE75620_Read8Bit(0U, 0U, &u8Data);

    Test_Check((uint8_t)(eStatus == DRV_TLE75620_OK),
               "8-bit register read");

    if (eStatus == DRV_TLE75620_OK)
    {
        (void)printf("Register data: 0x%02X\n", (unsigned int)u8Data);
    }
}

/**
 * @brief Tests 10-bit register read.
 */
static void Test_Read10Bit(void)
{
    uint16_t u16Data = 0U;
    DrvTLE75620_StatusType eStatus;

    eStatus = TLE75620_Read10Bit(0U, &u16Data);

    Test_Check((uint8_t)(eStatus == DRV_TLE75620_OK),
               "10-bit register read");

    if (eStatus == DRV_TLE75620_OK)
    {
        (void)printf("Register data: 0x%03X\n", (unsigned int)u16Data);
    }
}

/**
 * @brief Tests output channel enable and disable.
 *
 * @note
 * The current driver writes the complete output register.
 * It does not preserve other enabled output channels.
 */
static void Test_OutputControl(void)
{
    DrvTLE75620_StatusType eStatus;

    eStatus = TLE75620_SetOutput(TLE75620_OUT_TSL_FR,
                                 TLE75620_OUTPUT_ENABLE);

    Test_Check((uint8_t)(eStatus == DRV_TLE75620_OK),
               "Enable TSL_FR output");

    eStatus = TLE75620_SetOutput(TLE75620_OUT_TSL_FR,
                                 TLE75620_OUTPUT_DISABLE);

    Test_Check((uint8_t)(eStatus == DRV_TLE75620_OK),
               "Disable TSL_FR output");
}

/*============================================================================*/
/* Main application                                                           */
/*============================================================================*/

/**
 * @brief Main entry point for TLE75620 hardware testing.
 *
 * @return 0U Test application completed without failures.
 * @return 1U One or more tests failed.
 */
int main(void)
{
    SYSCFG_DL_init();

    s_u32PassedTests = 0U;
    s_u32FailedTests = 0U;

    (void)printf("\nTLE75620 HARDWARE TEST STARTED\n");

    Test_SPIInitialization();

    if (s_u32FailedTests == 0U)
    {
        Test_DeviceInitialization();
    }

    if (s_u32FailedTests == 0U)
    {
        Test_Write8Bit();
        Test_Write10Bit();
        Test_Read8Bit();
        Test_Read10Bit();
        Test_OutputControl();
    }

    (void)printf("\nTLE75620 TEST SUMMARY\n");
    (void)printf("Passed: %lu\n", (unsigned long)s_u32PassedTests);
    (void)printf("Failed: %lu\n", (unsigned long)s_u32FailedTests);

    return (s_u32FailedTests == 0U) ? 0 : 1;
}
