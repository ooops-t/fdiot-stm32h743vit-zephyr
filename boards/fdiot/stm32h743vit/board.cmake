board_runner_args(openocd "--config=${BOARD_DIR}/support/openocd.cfg")
board_runner_args(openocd --cmd-post-verify "reset halt")

include(${ZEPHYR_BASE}/boards/common/openocd-stm32.board.cmake)
