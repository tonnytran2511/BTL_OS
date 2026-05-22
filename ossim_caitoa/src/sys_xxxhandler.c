#include "../include/common.h"
#include "../include/syscall.h"
#include <stdio.h>

// BẮT BUỘC có 2 dấu gạch dưới ở đây
int __sys_xxxhandler(struct krnl_t *krnl, uint32_t pid, struct sc_regs* regs) {
    if (regs != NULL) {
        printf("The first system call parameter %d\n", (int)regs->a1);
    }
    return 0;
}