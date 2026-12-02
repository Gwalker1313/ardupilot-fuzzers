#pragma once

#define PACKED __attribute__((packed))
#define ARRAY_SIZE(array) (sizeof(array) / sizeof((array)[0]))
#define HAL_PROGRAM_SIZE_LIMIT_KB 0
