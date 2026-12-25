    .text
    .arm


// Double a < b: 1 or 0, 0 when unordered.
    .global _dls
    .type _dls, @function
_dls:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _dls_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _dls_check_b_nan
_dls_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _dls_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    movcc r0, #1
    movcs r0, #0
    bx lr
_dls_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    movcc r0, #1
    movcs r0, #0
    bx lr
_dls_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _dls_compare
_dls_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b _dls_compare
    .size _dls, . - _dls

// Double a <= b: 1 or 0, 0 when unordered.
    .global _dleq
    .type _dleq, @function
_dleq:
    // ip = 0x00200000: cmn ip, hi << 1 carries when the exponent is all ones (infinity or NaN)
    mov ip, #2097152
    // a's exponent all ones?
    cmn ip, r1, lsl #1
    bcs _dleq_check_a_nan
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcs _dleq_check_b_nan
_dleq_compare:
    // a sign bit set in either high word: compare the other way round
    orrs ip, r3, r1
    bmi _dleq_sign_set
    // compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    movls r0, #1
    movhi r0, #0
    bx lr
_dleq_sign_set:
    // +0 and -0: high words that are only sign bits and zero low words count as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #1
    bxeq lr
    // reversed: compare the high words, then the low words
    cmp r3, r1
    cmpeq r2, r0
    movls r0, #1
    movhi r0, #0
    bx lr
_dleq_check_a_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // a's mantissa low word set: a NaN, not infinity
    cmp r0, #0
    movhi r0, #0
    bxhi lr
    // b's exponent all ones?
    cmn ip, r3, lsl #1
    bcc _dleq_compare
_dleq_check_b_nan:
    // exponent all ones: mantissa bits in the high word make it a NaN (the unordered result)
    movne r0, #0
    bxne lr
    // b's mantissa low word set: a NaN, not infinity
    cmp r2, #0
    movhi r0, #0
    bxhi lr
    b _dleq_compare
    .size _dleq, . - _dleq

// Double ordered compare of r1:r0 (a) with r3:r2 (b) into the flags; unordered sets them with adds (0xff000000 +
//   0x10000000).
    .global CompareDoublesOrderedFlags
    .type CompareDoublesOrderedFlags, @function
CompareDoublesOrderedFlags:
    // ip = 0x00200000: adding a high word shifted left by one to it carries when the exponent is all ones
    mov ip, #2097152
    // is a infinity or a NaN?
    cmn ip, r1, lsl #1
    bcs CompareDoublesOrderedFlags_check_nan_a
    // is b infinity or a NaN?
    cmn ip, r3, lsl #1
    bcs CompareDoublesOrderedFlags_check_nan_b
    .global CompareDoublesOrderedFlags_compare
CompareDoublesOrderedFlags_compare:
    // both are ordered: a set sign bit takes the other path
    orrs ip, r3, r1
    bmi CompareDoublesOrderedFlags_sign_set
    // both positive: compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    bx lr
CompareDoublesOrderedFlags_sign_set:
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
CompareDoublesOrderedFlags_check_nan_a:
    // a has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesOrderedFlags_check_low_a
    // unordered: set the flags with this add
    mov ip, #-16777216
    adds ip, ip, #268435456
    bx lr
CompareDoublesOrderedFlags_check_low_a:
    // a nonzero low mantissa is a NaN too
    cmp r0, #0
    bls CompareDoublesOrderedFlags_a_infinite
    // unordered: set the flags with this add
    mov ip, #-16777216
    adds ip, ip, #268435456
    bx lr
CompareDoublesOrderedFlags_a_infinite:
    // a is an infinity: compare unless b has an all-ones exponent as well
    cmn ip, r3, lsl #1
    bcc CompareDoublesOrderedFlags_compare
CompareDoublesOrderedFlags_check_nan_b:
    // b has an all-ones exponent: a nonzero high mantissa is a NaN
    beq CompareDoublesOrderedFlags_check_low_b
    // unordered: set the flags with this add
    mov ip, #-16777216
    adds ip, ip, #268435456
    bx lr
CompareDoublesOrderedFlags_check_low_b:
    // a nonzero low mantissa is a NaN too, else b is an infinity: compare
    cmp r2, #0
    bls CompareDoublesOrderedFlags_compare
    // unordered: set the flags with this add
    mov ip, #-16777216
    adds ip, ip, #268435456
    bx lr
    .size CompareDoublesOrderedFlags, . - CompareDoublesOrderedFlags

// Entry into CompareDoublesOrderedFlags past its NaN tests: the same compare into the flags.
    .global CompareDoublesOrderedNoNanCheck
    .type CompareDoublesOrderedNoNanCheck, @function
CompareDoublesOrderedNoNanCheck:
    // compare r1:r0 with r3:r2; the flags are the result
    b CompareDoublesOrderedFlags_compare
    .size CompareDoublesOrderedNoNanCheck, . - CompareDoublesOrderedNoNanCheck
