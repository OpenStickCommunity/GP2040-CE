// Board header for the HauteBox One (RP2350B, QFN80, 4MB flash)
// NOTE: also included by the assembler, preprocessor directives only

#ifndef _BOARDS_HAUTEBOX_ONE_H
#define _BOARDS_HAUTEBOX_ONE_H

pico_board_cmake_set(PICO_PLATFORM, rp2350)

#define HAUTEBOX_ONE

#define PICO_RP2350A 0

#define PICO_BOOT_STAGE2_CHOOSE_W25Q080 1

#ifndef PICO_FLASH_SPI_CLKDIV
#define PICO_FLASH_SPI_CLKDIV 2
#endif

pico_board_cmake_set_default(PICO_FLASH_SIZE_BYTES, (4 * 1024 * 1024))
#ifndef PICO_FLASH_SIZE_BYTES
#define PICO_FLASH_SIZE_BYTES (4 * 1024 * 1024)
#endif

pico_board_cmake_set_default(PICO_RP2350_A2_SUPPORTED, 1)
#ifndef PICO_RP2350_A2_SUPPORTED
#define PICO_RP2350_A2_SUPPORTED 1
#endif

#endif
