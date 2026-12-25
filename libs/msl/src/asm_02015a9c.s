    .text
    .arm


// Double a != b: 1 when unordered or different, 0 when equal.
    .global _dneq
    .type _dneq, @function
_dneq:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _dneq_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _dneq_check_b_nan
_dneq_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _dneq_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    // different gives 1, equal gives 0
    movne r0, #1
    moveq r0, #0
    bx lr
_dneq_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    // different gives 1, equal gives 0
    movne r0, #1
    moveq r0, #0
    bx lr
_dneq_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #1
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #1
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _dneq_compare
_dneq_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #1
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #1
    bxhi lr
    b _dneq_compare
    .size _dneq, . - _dneq

// Double a == b: 1 when equal, 0 when unordered or different.
    .global _deq
    .type _deq, @function
_deq:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _deq_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _deq_check_b_nan
_deq_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _deq_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #1
    // equal gives 1, different gives 0
    movne r0, #0
    bx lr
_deq_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #1
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #1
    // equal gives 1, different gives 0
    movne r0, #0
    bx lr
_deq_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _deq_compare
_deq_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b _deq_compare
    .size _deq, . - _deq

// Double equality of r1:r0 (a) and r3:r2 (b) into the Z flag; unordered sets ne (movs ip, #1).
    .global CompareDoublesEqualFlags
    .type CompareDoublesEqualFlags, @function
CompareDoublesEqualFlags:
    // ip = 0x00200000: adding a high word shifted left by one to it carries when the exponent is all ones
    mov ip, #2097152
    // is a infinity or a NaN?
    cmn ip, r1, lsl #1
    bcs CompareDoublesEqualFlags_check_nan_a
    // is b infinity or a NaN?
    cmn ip, r3, lsl #1
    bcs CompareDoublesEqualFlags_check_nan_b
    .global CompareDoublesEqualFlags_compare
CompareDoublesEqualFlags_compare:
    // both are ordered: a set sign bit takes the other path
    orrs ip, r3, r1
    bmi CompareDoublesEqualFlags_sign_set
    // both positive: compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    bx lr
CompareDoublesEqualFlags_sign_set:
    // +0 and -0: everything but the sign bits zero counts as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    bxeq lr
    // a sign bit set: compare the raw words the other way round
    cmp r3, r1
    cmpeq r2, r0
    bx lr
CompareDoublesEqualFlags_check_nan_a:
    // a has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesEqualFlags_check_low_a
    // unordered: the flags say not equal
    movs ip, #1
    bx lr
CompareDoublesEqualFlags_check_low_a:
    // a nonzero low mantissa is a NaN too
    cmp r0, #0
    bls CompareDoublesEqualFlags_a_infinite
    // unordered: the flags say not equal
    movs ip, #1
    bx lr
CompareDoublesEqualFlags_a_infinite:
    // a is an infinity: compare unless b has an all-ones exponent as well
    cmn ip, r3, lsl #1
    bcc CompareDoublesEqualFlags_compare
CompareDoublesEqualFlags_check_nan_b:
    // b has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesEqualFlags_check_low_b
    // unordered: the flags say not equal
    movs ip, #1
    bx lr
CompareDoublesEqualFlags_check_low_b:
    // a nonzero low mantissa is a NaN too, else b is an infinity: compare
    cmp r2, #0
    bls CompareDoublesEqualFlags_compare
    // unordered: the flags say not equal
    movs ip, #1
    bx lr
    .size CompareDoublesEqualFlags, . - CompareDoublesEqualFlags

// Entry into CompareDoublesEqualFlags past its NaN tests: the same compare into the flags.
    .global CompareDoublesEqualNoNanCheck
    .type CompareDoublesEqualNoNanCheck, @function
CompareDoublesEqualNoNanCheck:
    // compare r1:r0 with r3:r2; the flags are the result
    b CompareDoublesEqualFlags_compare
    .size CompareDoublesEqualNoNanCheck, . - CompareDoublesEqualNoNanCheck
