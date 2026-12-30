    .text
    .arm


// Double a > b: 1 or 0, 0 when unordered.
    .global _dgr
    .type _dgr, @function
_dgr:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _dgr_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _dgr_check_b_nan
_dgr_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _dgr_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    movhi r0, #1
    movls r0, #0
    bx lr
_dgr_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    movhi r0, #1
    movls r0, #0
    bx lr
_dgr_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _dgr_compare
_dgr_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b _dgr_compare
    .size _dgr, . - _dgr

// Double a >= b: 1 or 0, 0 when unordered.
    .global _dgeq
    .type _dgeq, @function
_dgeq:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _dgeq_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _dgeq_check_b_nan
_dgeq_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _dgeq_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    movcs r0, #1
    movcc r0, #0
    bx lr
_dgeq_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #1
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    movcs r0, #1
    movcc r0, #0
    bx lr
_dgeq_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _dgeq_compare
_dgeq_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b _dgeq_compare
    .size _dgeq, . - _dgeq

// Double ordered compare of r1:r0 (a) with r3:r2 (b) into the flags; unordered sets them with adds (0 + 0).
    .global CompareDoublesOrderedFlagsZeroAdd
    .type CompareDoublesOrderedFlagsZeroAdd, @function
CompareDoublesOrderedFlagsZeroAdd:
    // ip = 0x00200000: adding a high word shifted left by one to it carries when the exponent is all ones
    mov ip, #2097152
    // is a infinity or a NaN?
    cmn ip, r1, lsl #1
    bcs CompareDoublesOrderedFlagsZeroAdd_check_nan_a
    // is b infinity or a NaN?
    cmn ip, r3, lsl #1
    bcs CompareDoublesOrderedFlagsZeroAdd_check_nan_b
    .global CompareDoublesOrderedFlagsZeroAdd_compare
CompareDoublesOrderedFlagsZeroAdd_compare:
    // both are ordered: a set sign bit takes the other path
    orrs ip, r3, r1
    bmi CompareDoublesOrderedFlagsZeroAdd_sign_set
    // both positive: compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    bx lr
CompareDoublesOrderedFlagsZeroAdd_sign_set:
    // +0 and -0: everything but the sign bits zero counts as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    // both zero: set the flags to equal and return
    cmpeq r1, r1
    bxeq lr
    // a sign bit set: compare the raw words the other way round
    cmp r3, r1
    cmpeq r2, r0
    bx lr
CompareDoublesOrderedFlagsZeroAdd_check_nan_a:
    // a has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesOrderedFlagsZeroAdd_check_low_a
    // unordered: set the flags with this add
    mov ip, #0
    adds ip, ip, #0
    bx lr
CompareDoublesOrderedFlagsZeroAdd_check_low_a:
    // a nonzero low mantissa is a NaN too
    cmp r0, #0
    bls CompareDoublesOrderedFlagsZeroAdd_a_infinite
    // unordered: set the flags with this add
    mov ip, #0
    adds ip, ip, #0
    bx lr
CompareDoublesOrderedFlagsZeroAdd_a_infinite:
    // a is an infinity: compare unless b has an all-ones exponent as well
    cmn ip, r3, lsl #1
    bcc CompareDoublesOrderedFlagsZeroAdd_compare
CompareDoublesOrderedFlagsZeroAdd_check_nan_b:
    // b has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesOrderedFlagsZeroAdd_check_low_b
    // unordered: set the flags with this add
    mov ip, #0
    adds ip, ip, #0
    bx lr
CompareDoublesOrderedFlagsZeroAdd_check_low_b:
    // a nonzero low mantissa is a NaN too, else b is an infinity: compare
    cmp r2, #0
    bls CompareDoublesOrderedFlagsZeroAdd_compare
    // unordered: set the flags with this add
    mov ip, #0
    adds ip, ip, #0
    bx lr
    .size CompareDoublesOrderedFlagsZeroAdd, . - CompareDoublesOrderedFlagsZeroAdd

// Entry into CompareDoublesOrderedFlagsZeroAdd past its NaN tests: the same compare into the flags.
    .global CompareDoublesZeroAddNoNanCheck
    .type CompareDoublesZeroAddNoNanCheck, @function
CompareDoublesZeroAddNoNanCheck:
    // compare r1:r0 with r3:r2; the flags are the result
    b CompareDoublesOrderedFlagsZeroAdd_compare
    .size CompareDoublesZeroAddNoNanCheck, . - CompareDoublesZeroAddNoNanCheck
