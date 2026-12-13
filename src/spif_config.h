/**
 * @file        spif_config.h
 * @brief       Build time configuration for the spif library.
 * @version     3.0.0
 *
 * @author      Nima Askari (NimaLTD)
 * @website     https://nimaltd.com
 * @email       nima.askari@gmail.com
 * @github      https://www.github.com/nimaltd
 * @linkedin    https://www.linkedin.com/in/nimaltd
 * @youtube     https://www.youtube.com/@nimaltd
 * @instagram   https://instagram.com/github.nimaltd
 *
 * @copyright   (c) 2026 Nima Askari (NimaLTD)
 *              SPDX-License-Identifier: Apache-2.0
 *              See LICENSE.md in the project root for the full license text.
 *
 * @note        Your settings go between the USER CODE markers. The installer
 *              replaces the rest of this file on every update and keeps what
 *              is between them, so a setting you changed is never lost.
 */

#ifndef SPIF_CONFIG_H
#define SPIF_CONFIG_H

/*
 * ****************************************************************************************************
 * Configuration
 * ****************************************************************************************************
*/

/* USER CODE BEGIN SPIF_CONFIGURATION */

/* How the calls behave. One of:
     SPIF_MODE_BLOCKING      spif_read(), spif_write() and the erases return
                             once done. The smallest code, and the handle
                             carries no job.
     SPIF_MODE_NON_BLOCKING  spif_read_nb(), spif_write_nb() and the erases'
                             _nb forms start a job and return at once, and
                             spif_process() moves it on from your main loop or
                             state machine. The calls that wait are there too.
   A call that waits sleeps between its questions only with an RTOS, so other
   threads run. Without one it asks again at once. */
#define SPIF_MODE                       SPIF_MODE_BLOCKING

/* How reads and writes move their data. One of:
     SPIF_TRANSFER_POLLING  the CPU moves it
     SPIF_TRANSFER_DMA      the DMA moves it, and the CPU is free for a job or,
                            with an RTOS, for other threads
   With DMA, give the SPI a DMA channel for TX and one for RX in CubeMX, and
   turn on the SPI global interrupt. */
#define SPIF_TRANSFER                   SPIF_TRANSFER_POLLING

/* With SPIF_MODE_NON_BLOCKING and by polling, the most one call reads, in
   bytes, from 1 to 32768: spif_read_nb() reads the first piece and each
   spif_process() the next, so no call keeps your code longer than one piece
   takes. 4 KB take 1.6 ms at 21 MHz. Bigger is a little faster in all, since
   each piece sends its read command again, 5 or 6 bytes. Not used otherwise. */
#define SPIF_POLL_CHUNK                 4096U

/* How long each step may take, in milliseconds, before it ends with
   SPIF_ERR_TIMEOUT. Each is the longest time in a Winbond W25Q128JV's
   datasheet plus half again. Check your chip's datasheet and fit them to it:
   a bigger or an older chip can take longer. HAL_MAX_DELAY in any of them
   waits for ever. */

/* Waiting for another thread to finish with the chip. HAL_MAX_DELAY waits as
   long as it takes, which is safe: whoever has the chip gives it back within
   the times below. */
#define SPIF_TIMEOUT_MUTEX_MS           HAL_MAX_DELAY

/* One SPI transfer of up to 32 KB. That takes 13 ms at 21 MHz, and 262 ms at
   1 MHz, the slowest clock this allows for. */
#define SPIF_TIMEOUT_TRANSFER_MS        400U

/* Storing one 256 byte page: 3 ms at most. */
#define SPIF_TIMEOUT_PAGE_MS            5U

/* Erasing one sector, the smallest part the chip erases: 400 ms at most for
   4 KB. A chip with 64 KB or 256 KB sectors takes as long as for a block. */
#define SPIF_TIMEOUT_SECTOR_MS          600U

/* Erasing a 32 KB block: 1.6 s at most. */
#define SPIF_TIMEOUT_BLOCK32_MS         2400U

/* Erasing a 64 KB block: 2 s at most. */
#define SPIF_TIMEOUT_BLOCK_MS           3000U

/* Erasing the whole chip, for each MB it holds: 200 s at most for 16 MB. */
#define SPIF_TIMEOUT_CHIP_PER_MB_MS     18750U

/* USER CODE END SPIF_CONFIGURATION */

#endif /* SPIF_CONFIG_H */
