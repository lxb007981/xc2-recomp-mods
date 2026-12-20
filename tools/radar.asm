// 002C6D4C 4 Check the owner of the object list before applying the FSID gate.
    b @2c6d8c

// 002C6D74 64 Only type 9 in the shared minimap and area map list skips FSID. Preserve the vector and allocator.
    stp xzr, xzr, [x8]
    stp xzr, x0, [x8, #16]
    str w21, [x8, #32]
    add x23, x8, #40
    str x23, [x19, #0x448]
    b @2c6e40
    adrp x9, #0xba0000
    ldr x9, [x9, #0x418]
    ldr x9, [x9]
    mov w10, #0xf4b0
    add x9, x9, x10
    cmp w21, #9
    ccmp x9, x19, #0, eq
    csel w8, wzr, w8, eq
    mov w0, wzr
    b @2c6d50

// 003DE310 16 Skip padding on the map loop. For gathering points read the native depleted flag and select tint 0 or 2.
    b @3de320
    bl @68afd0
    lsl w22, w0, #1
    b @3deae4

// 003DEAD4 36 Only untinted group 7 is a gathering point. Reuse the common x10/x11 setup after the icon lookup.
    cmp w28, #7
    ccmp w22, #0, #0, eq
    mov x0, x27
    b.eq @3de314
    sub w8, w28, #5
    adrp x9, #0x853000
    add x9, x9, #0x7d0
    ldr w8, [x9, w8, uxtw #2]
    b @3dec60

// 003DEC58 4 Group 5 enters the relocated native icon lookup directly.
    b @3deae4

// 003DEC78 4 Keep the two low tint bits in each minimap marker.
    and w13, w22, #3

// 003DF1E0 4 Type 3 or 9. Check opened state before resolving any skills.
    b.eq @3df368

// 003DF288 4 No field skill. Continue with normal type checks.
    cbz w0, @3df2dc

// 003DF294 4 Unavailable skill. Only a chest gets a fallback marker.
    tbz w0, #0, @3df384

// 003DF2A0 4 Completed skill. Same fallback.
    tbnz w0, #0, @3df384

// 003DF2D0 20 Use skill icons if enabled. Otherwise fall back to gathering with the menuMapImage check.
    mov w0, #0x30
    bl @3c8180
    cbnz w0, @3df278
    cmp w23, #9
    b.eq @3df424

// 003DF364 44 Original inputs at 364 are groups 0 or 1 only. 368 reads chest state, 384 handles skill fallback.
    b @3df4d0
    cmp w23, #9
    b.ne @3df278
    mov x0, x22
    bl @66a510
    cmp w0, #1
    b.eq @3df4d8
    b @3df2d0
    cmp w23, #9
    b.eq @3df424
    b @3df4d8

// 004E0DDC 4 For hidden filters check whether this is gathering or salvage.
    cbz w0, @4e0fd0

// 004E0FD0 16 Only HUD groups 7 and 9 stay on regardless of the map filter.
    cmp w20, #7
    ccmp w20, #9, #4, ne
    b.eq @4e0de0
    b @4e0dc0

// 0053A924 4 Area map: check type 9 before skill lookup. Types 3 and 4 still use the original lookup.
    b.eq @53b458

// 0053A9DC 4 Unavailable field skill: keep unopened chests only.
    tbz w0, #0, @53b474

// 0053A9E8 4 Completed field skill: check for an unopened chest.
    tbnz w0, #0, @53b474

// 0053A9F8 4 No field skill: send ordinary chests through the gathering layer and floor checks.
    b.ne @53b474

// 0053ABE0 56 Area map: w0 is the object type. Reuse the minimap palette and the native pane lifetime.
    cmp w0, #28
    b.eq @53b484
    cmp w0, #9
    mov w8, #3
    csel w0, w8, wzr, eq
    b @53ac00
    nop
    nop
    bl @53bf60
    ldr x21, [sp, #0x80]
    sub x0, x29, #0xb0
    sub x1, x29, #0xd0
    stp s0, s1, [x29, #-0xd0]
    stur s2, [x29, #-0xc8]

// 0053B450 72 Share RGB initialization. Test chest state before skills, recover original type from sp+54 on fallback. Only type 28 reads depletion.
    mov w0, w19
    b @53ac00
    cmp w19, #9
    b.ne @53a9c0
    mov x0, x28
    bl @66a510
    cmp w0, #1
    b.eq @53a8c0
    b @53a9c0
    ldr w8, [sp, #0x54]
    cmp w8, #9
    b.eq @53aa38
    b @53a8c0
    mov x0, x28
    bl @68afd0
    lsl w0, w0, #1
    b @53ac00
    nop

// 0053BDEC 12 Type 9 gets tint 3. Preserve original type 3 and 4 branch and common epilogue.
    cmp w0, #9
    csetm w0, eq
    b @53be24

// 0053BF88 56 Both maps: tint 3 is gold, 2 is dim (11/32), 0 and 1 use the original palette.
    cmp w0, #3
    b.hs @53bfb0
    fmov s0, #0.34375
    cmp w0, #2
    b.eq @53c014
    mov w9, #12
    umaddl x9, w0, w9, x8
    ldp s0, s1, [x9]
    ldr s2, [x9, #8]
    b @53bfbc
    fmov s0, #1.0
    fmov s1, #0.625
    fmov s2, #0.125
    ldp x20, x19, [sp, #0x10]

// 0053C014 12 End padding in the HUD palette function. Apply the same multiplier to green and blue.
    fmov s1, s0
    fmov s2, s0
    b @53bfbc
