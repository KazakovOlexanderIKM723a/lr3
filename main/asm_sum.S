#include "soc/rtc_cntl_reg.h"
#include "soc/rtc_io_reg.h"
#include "soc/soc_ulp.h"

.global entry
.text

entry:
    MOVE R0, 50
    MOVE R1, 10

    ADD R2, R0, R1
    MOVE R3, 100
    ST R2, R3, 0

    SUB R2, R0, R1
    MOVE R3, 101
    ST R2, R3, 0

    LSH R2, R0, 1
    MOVE R3, 102
    ST R2, R3, 0

    RSH R2, R0, 1
    MOVE R3, 103
    ST R2, R3, 0

    AND R2, R0, R1
    MOVE R3, 104
    ST R2, R3, 0

    OR R2, R0, R1
    MOVE R3, 105
    ST R2, R3, 0

    HALT