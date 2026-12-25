    .text
    .arm

// Float three-way compare: 0 equal, 1 less, 2 greater, 3 unordered.
    .global CompareFloatsThreeWay
    .type CompareFloatsThreeWay, @function
CompareFloatsThreeWay:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    movcc r0, #3
    bxcc lr
    // is b a NaN?
    cmp r3, r1, lsl #1
    movcc r0, #3
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    moveq r0, #0
    movlt r0, #1
    movgt r0, #2
    bx lr
    .size CompareFloatsThreeWay, . - CompareFloatsThreeWay

// Float three-way compare like CompareFloatsThreeWay, with the two NaN tests merged (cmpcs).
    .global CompareFloatsThreeWayMerged
    .type CompareFloatsThreeWayMerged, @function
CompareFloatsThreeWayMerged:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    movcc r0, #3
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    moveq r0, #0
    movlt r0, #1
    movgt r0, #2
    bx lr
    .size CompareFloatsThreeWayMerged, . - CompareFloatsThreeWayMerged

// Float a != b: 1 when unordered or different, 0 when equal (+0 and -0 equal).
    .global _fneq
    .type _fneq, @function
_fneq:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    movcc r0, #1
    bxcc lr
    // is b a NaN?
    cmp r3, r1, lsl #1
    movcc r0, #1
    bxcc lr
    // +0 and -0: both zero apart from the sign bits counts as equal
    orr r3, r0, r1
    movs r3, r3, lsl #1
    moveq r0, #0
    bxeq lr
    // compare the converted values
    cmp r0, r1
    // different gives 1, equal gives 0
    movne r0, #1
    moveq r0, #0
    bx lr
    .size _fneq, . - _fneq

// Float a == b: 1 when equal (+0 and -0 equal), 0 when unordered or different.
    .global _feq
    .type _feq, @function
_feq:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    movcc r0, #0
    bxcc lr
    // is b a NaN?
    cmp r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    // +0 and -0: both zero apart from the sign bits counts as equal
    orr r3, r0, r1
    movs r3, r3, lsl #1
    moveq r0, #1
    bxeq lr
    // compare the converted values
    cmp r0, r1
    moveq r0, #1
    // equal gives 1, different gives 0
    movne r0, #0
    bx lr
    .size _feq, . - _feq

// Float equality into the Z flag; unordered sets ne (movs r2, #1).
    .global CompareFloatsEqualFlags
    .type CompareFloatsEqualFlags, @function
CompareFloatsEqualFlags:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    bcs CompareFloatsEqualFlags_check_b
    // unordered: the flags say not equal
    movs r2, #1
    bx lr
CompareFloatsEqualFlags_check_b:
    // is b a NaN?
    cmp r3, r1, lsl #1
    bcs CompareFloatsEqualFlags_compare
    // unordered: the flags say not equal
    movs r2, #1
    bx lr
CompareFloatsEqualFlags_compare:
    // +0 and -0: both zero apart from the sign bits counts as equal
    orr r3, r0, r1
    movs r3, r3, lsl #1
    bxeq lr
    // compare the converted values
    cmp r0, r1
    bx lr
    .size CompareFloatsEqualFlags, . - CompareFloatsEqualFlags

// Float a < b: 1 or 0, 0 when unordered.
    .global _fls
    .type _fls, @function
_fls:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    movlt r0, #1
    movge r0, #0
    bx lr
    .size _fls, . - _fls

// Float a <= b: 1 or 0, 0 when unordered.
    .global _fleq
    .type _fleq, @function
_fleq:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    movle r0, #1
    movgt r0, #0
    bx lr
    .size _fleq, . - _fleq

// Float ordered compare into the flags; unordered sets the flags with adds (0xff000000 + 0x10000000).
    .global CompareFloatsOrderedFlags
    .type CompareFloatsOrderedFlags, @function
CompareFloatsOrderedFlags:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    bcs CompareFloatsOrderedFlags_compare
    // unordered: set the flags with the add below
    mov r2, #-16777216
    adds r2, r2, #268435456
    bx lr
CompareFloatsOrderedFlags_compare:
    // +0 and -0: both zero apart from the sign bits counts as equal
    orr r3, r0, r1
    movs r3, r3, lsl #1
    cmpeq r0, r0
    bxeq lr
    // a sign bit set: the raw words compare the other way round
    orrs r2, r0, r1
    bmi CompareFloatsOrderedFlags_sign_set
    // compare the converted values
    cmp r0, r1
    bx lr
CompareFloatsOrderedFlags_sign_set:
    cmp r1, r0
    bx lr
    .size CompareFloatsOrderedFlags, . - CompareFloatsOrderedFlags

// Float a > b: 1 or 0, 0 when unordered.
    .global _fgr
    .type _fgr, @function
_fgr:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    movgt r0, #1
    movle r0, #0
    bx lr
    .size _fgr, . - _fgr

// Float a >= b: 1 or 0, 0 when unordered.
    .global _fgeq
    .type _fgeq, @function
_fgeq:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    // negative a: sign-magnitude to two's complement, -(a & 0x7fffffff); same for b below
    cmp r0, #0
    bicmi r0, r0, #-2147483648
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #-2147483648
    rsbmi r1, r1, #0
    // compare the converted values
    cmp r0, r1
    movge r0, #1
    movlt r0, #0
    bx lr
    .size _fgeq, . - _fgeq

// Float ordered compare into the flags; unordered returns the flags of the NaN test.
    .global CompareFloatsOrderedFlagsKeepNanTest
    .type CompareFloatsOrderedFlagsKeepNanTest, @function
CompareFloatsOrderedFlagsKeepNanTest:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    // if a is not, is b a NaN?
    cmpcs r3, r1, lsl #1
    bcs CompareFloatsOrderedFlagsKeepNanTest_compare
    bx lr
CompareFloatsOrderedFlagsKeepNanTest_compare:
    // +0 and -0: both zero apart from the sign bits counts as equal
    orr r3, r0, r1
    movs r3, r3, lsl #1
    cmpeq r0, r0
    bxeq lr
    // a sign bit set: the raw words compare the other way round
    orrs r2, r0, r1
    bmi CompareFloatsOrderedFlagsKeepNanTest_sign_set
    // compare the converted values
    cmp r0, r1
    bx lr
CompareFloatsOrderedFlagsKeepNanTest_sign_set:
    cmp r1, r0
    bx lr
    .size CompareFloatsOrderedFlagsKeepNanTest, . - CompareFloatsOrderedFlagsKeepNanTest

// Float unordered test: 1 when either argument is a NaN, else 0.
    .global FloatsAreUnordered
    .type FloatsAreUnordered, @function
FloatsAreUnordered:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    movcc r0, #1
    bxcc lr
    // is b a NaN?
    cmp r3, r1, lsl #1
    movcc r0, #1
    bxcc lr
    mov r0, #0
    bx lr
    .size FloatsAreUnordered, . - FloatsAreUnordered

// Float ordered test: 0 when either argument is a NaN, else 1.
    .global FloatsAreOrdered
    .type FloatsAreOrdered, @function
FloatsAreOrdered:
    // r3 = 0xff000000: a float shifted left by one is above this only when it is a NaN
    mov r3, #-16777216
    // is a a NaN? (carry clear: yes)
    cmp r3, r0, lsl #1
    movcc r0, #0
    bxcc lr
    // is b a NaN?
    cmp r3, r1, lsl #1
    movcc r0, #0
    bxcc lr
    mov r0, #1
    bx lr
    .size FloatsAreOrdered, . - FloatsAreOrdered

// Double three-way compare of r1:r0 (a) with r3:r2 (b): 0 equal, 1 less, 2 greater, 3 unordered.
    .global CompareDoublesThreeWay
    .type CompareDoublesThreeWay, @function
CompareDoublesThreeWay:
    // ip = 0x00200000: adding a high word shifted left by one to it carries when the exponent is all ones
    mov ip, #2097152
    // is a infinity or a NaN?
    cmn ip, r1, lsl #1
    bcs CompareDoublesThreeWay_check_nan_a
    // is b infinity or a NaN?
    cmn ip, r3, lsl #1
    bcs CompareDoublesThreeWay_check_nan_b
CompareDoublesThreeWay_compare:
    // both are ordered: a set sign bit takes the other path
    orrs ip, r3, r1
    bmi CompareDoublesThreeWay_sign_set
    // both positive: compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #0
    movcc r0, #1
    movhi r0, #2
    bx lr
CompareDoublesThreeWay_sign_set:
    // +0 and -0: everything but the sign bits zero counts as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    // a sign bit set: compare the raw words the other way round
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #0
    movcc r0, #1
    movhi r0, #2
    bx lr
CompareDoublesThreeWay_check_nan_a:
    // a has an all-ones exponent: a nonzero high mantissa is a NaN
    movne r0, #3
    bxne lr
    // a nonzero low mantissa is a NaN too
    cmp r0, #0
    movhi r0, #3
    bxhi lr
    // a is an infinity: compare unless b has an all-ones exponent as well
    cmn ip, r3, lsl #1
    bcc CompareDoublesThreeWay_compare
CompareDoublesThreeWay_check_nan_b:
    // b has an all-ones exponent: a nonzero high mantissa is a NaN
    movne r0, #3
    bxne lr
    // a nonzero low mantissa is a NaN too
    cmp r2, #0
    movhi r0, #3
    bxhi lr
    // b is an infinity: compare
    b CompareDoublesThreeWay_compare
    .size CompareDoublesThreeWay, . - CompareDoublesThreeWay

// Double three-way compare of r1:r0 (a) with r3:r2 (b): 0 equal, 1 less, 2 greater, 3 unordered.
    .global CompareDoublesThreeWayTwin
    .type CompareDoublesThreeWayTwin, @function
CompareDoublesThreeWayTwin:
    // ip = 0x00200000: adding a high word shifted left by one to it carries when the exponent is all ones
    mov ip, #2097152
    // is a infinity or a NaN?
    cmn ip, r1, lsl #1
    bcs CompareDoublesThreeWayTwin_check_nan_a
    // is b infinity or a NaN?
    cmn ip, r3, lsl #1
    bcs CompareDoublesThreeWayTwin_check_nan_b
CompareDoublesThreeWayTwin_compare:
    // both are ordered: a set sign bit takes the other path
    orrs ip, r3, r1
    bmi CompareDoublesThreeWayTwin_sign_set
    // both positive: compare the high words, then the low words
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #0
    movcc r0, #1
    movhi r0, #2
    bx lr
CompareDoublesThreeWayTwin_sign_set:
    // +0 and -0: everything but the sign bits zero counts as equal
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    // a sign bit set: compare the raw words the other way round
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #0
    movcc r0, #1
    movhi r0, #2
    bx lr
CompareDoublesThreeWayTwin_check_nan_a:
    // a has an all-ones exponent: a nonzero high mantissa is a NaN
    movne r0, #3
    bxne lr
    // a nonzero low mantissa is a NaN too
    cmp r0, #0
    movhi r0, #3
    bxhi lr
    // a is an infinity: compare unless b has an all-ones exponent as well
    cmn ip, r3, lsl #1
    bcc CompareDoublesThreeWayTwin_compare
CompareDoublesThreeWayTwin_check_nan_b:
    // b has an all-ones exponent: a nonzero high mantissa is a NaN
    movne r0, #3
    bxne lr
    // a nonzero low mantissa is a NaN too
    cmp r2, #0
    movhi r0, #3
    bxhi lr
    // b is an infinity: compare
    b CompareDoublesThreeWayTwin_compare
    .size CompareDoublesThreeWayTwin, . - CompareDoublesThreeWayTwin
