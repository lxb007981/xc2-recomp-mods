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

// 003DEA88 12 Only undiscovered type 21 landmarks reach HUD group 5. Keep the native MAPJUMPID and FormationId checks.
    mov w22, #8
    b @3deb10
    nop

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

// 003DEC78 4 Resolve chest height before storing the marker. Preserve x8-x11 and s0-s3 for the native projection.
    bl @53b4ac

// 003DF1E0 4 Type 3 or 9. Check opened state before resolving any skills.
    b.eq @3df368

// 003DF1EC 24 Read category first. For travel landmarks hide discovered rows and keep the shared floor check.
    b @3df204
    mov x0, x22
    bl @689340
    cbnz w0, @3df4d8
    mov w8, #5
    b @3df444

// 003DF21C 12 Categories 0 and 1 support travel. Ordinary locations keep group 6 and its discovery check.
    b.eq @3df1f0
    mov w8, #6
    b @3df394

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

// 004E1034 4 Defer the handle lookup until after the native capacity check at 4E1084.
    nop

// 004E1048 28 Use the bounds-checked HUD pane once. After the native frame is set, apply the chest override.
    b @4e1070
    bl @78a5d0
    ldr w0, [x22, #0x28]
    sub x1, x29, #0x20
    mov w2, w20
    bl @53bf64
    b @4e10d0

// 004E1074 4 Preserve the marker pointer through positioning.
    nop

// 004E10C8 8 Load the original shape and use the existing live pane. No scale or position change.
    ldr w1, [x22]
    b @4e104c

// 0053A8B0 16 Preview markers bypass destination insertion even when the travel list is being built.
    ldr w9, [sp, #0x98]
    tbnz w9, #1, @53b254
    tbnz w8, #0, @53b254
    b @53ad50

// 0053A924 4 Area map: check type 9 before skill lookup. Types 3 and 4 still use the original lookup.
    b.eq @53b458

// 0053A9DC 4 Unavailable field skill: keep unopened chests only.
    tbz w0, #0, @53b474

// 0053A9E8 4 Completed field skill: check for an unopened chest.
    tbnz w0, #0, @53b474

// 0053A9F8 4 No field skill: send ordinary chests through the gathering layer and floor checks.
    b.ne @53b474

// 0053AA14 36 Check discovery after the native group and floor filters. Only type 21 in group 0 may preview.
    tst x0, #0xfe
    cset w19, ne
    b @53aa44
    ldr w8, [sp, #0x54]
    cmp w8, #21
    b.ne @53a8c0
    ldr w8, [sp, #0x94]
    cbnz w8, @53a8c0
    b @53acf0

// 0053AB00 4 Undiscovered rows must pass the preview checks.
    b.ne @53aa20

// 0053ABD8 68 Area map: compare only when the native player marker is eligible (sp+0xc). Other maps keep gold.
    mov w0, wzr
    b @53ac10
    cmp w0, #28
    b.eq @53b484
    cmp w0, #9
    b.ne @53abd8
    ldr w8, [sp, #0xc]
    mov w0, #3
    tbz w8, #0, @53ac10
    bl @307c80
    ldr s4, [x0, #4]
    ldr s1, [sp, #8]
    bl @53b4b8
    mov w0, w13
    sub x1, x29, #0xb0
    bl @53bf60
    ldr x21, [sp, #0x80]

// 0053AC48 4 Keep the Y coordinate for each ordinary or field skill point.
    cbz w8, @53ac78

// 0053AC4C 44 Reuse the saved type. Flag 2 draws a non-selectable landmark. Restrict previews to SYS_MapJumpList rows 1-361.
    ldr w9, [sp, #0x54]
    cmp w9, #21
    b.ne @53ace4
    b @53acfc
    b.eq @53ac28
    ldr w8, [sp, #0x98]
    tbz w8, #1, @53ad18
    cmp w22, #361
    b.hi @53ac28
    b @53ad18
    nop

// 0053AC78 8 Unused local below the player flag. Leave X and Z projection untouched.
    ldr s0, [x0, #4]
    str s0, [sp, #8]

// 0053ACE4 24 Keep type 44 on its native path. Only previews enter at 53ACF0.
    cmp w9, #44
    b.ne @53ac28
    b @53acfc
    mov w8, #2
    str w8, [sp, #0x98]
    b @53aba8

// 0053AD14 4 Test the MAPJUMPID zero flag before reading any coordinates.
    b @53ac5c

// 0053AD4C 4 Keep native list handling for discovered landmarks.
    b @53a8b0

// 0053B40C 16 Reuse the saved type and apply style 8 only to previews. Flag 2 also skips the native cursor association.
    ldr w8, [sp, #0x98]
    mov w0, #8
    tbnz w8, #1, @53ac10
    ldr w0, [sp, #0x54]

// 0053B450 72 Share RGB initialization. Test chest state before skills, recover original type from sp+54 on fallback. Only type 28 reads depletion.
    mov w0, w19
    b @53ac10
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
    b @53ac10
    nop

// 0053B498 20 Reuse the identical type 3/4 ShopID check. Only palette index 1 takes the shop path.
    mov x0, x28
    bl @53bdc0
    cmp w0, #1
    b.eq @53aba0
    b @53a8c0

// 0053B4AC 12 HUD entry: only the type 9 sentinel (-1) needs player Y. s1 is point Y, not map-relative Y.
    mov w13, w22
    tbz w22, #31, @53b4dc
    ldur s4, [x29, #-0x4c]

// 0053B4B8 40 Both maps: point Y minus player Y. Within +/-4 keep gold (3), above is 4 and below is 5.
    fsub s4, s1, s4
    fmov s5, #4.0
    fcmp s4, s5
    mov w13, #3
    cinc w13, w13, gt
    fneg s5, s5
    fcmp s4, s5
    mov w14, #5
    csel w13, w14, w13, mi
    ret

// 0053BDEC 12 Return -1 for type 9 until the HUD resolves height. Keep the native type 3 and 4 branch.
    cmp w0, #9
    csetm w0, eq
    b @53be24

// 0053BF60 4 Area map entry. HUD enters at +4 with w2 already set to the marker group.
    ldr w2, [sp, #0x94]

// 0053BF64 72 Style 8 tints the blue spiral green with palette 1. Reserve pink frame 2 for native selection.
    stp x1, x30, [sp, #-48]!
    cmp w0, #8
    csinc w0, w0, wzr, ne
    cmp w0, #3
    b.lo @53bfac
    stp w0, w2, [sp, #16]
    mov x0, x1
    bl @78a690
    cmp w0, #18
    ldp w8, w9, [sp, #16]
    b.lo @53bff8
    cmp w9, #8
    add w1, w8, #9
    add w10, w8, #12
    csel w1, w10, w1, hs
    ldr x0, [sp]
    bl @78a5d0
    mov w0, wzr

// 0053BFAC 48 Preserve native constants and dim depleted nodes. Custom sprites supply their own colors.
    fmov s0, #1.0
    cmp w0, #2
    b.ne @53bfbc
    fmov s0, #0.34375
    fmov s1, s0
    fmov s2, s0
    cmp w0, #1
    b.ne @53bfdc
    mov w8, #0xae14
    movk w8, #0x3f47, lsl #16
    fmov s0, w8
    fmov s2, wzr

// 0053BFDC 28 Reset the color on each pooled pane. Scale stays under native control.
    ldr x0, [sp]
    add x1, sp, #16
    stp s0, s1, [x1]
    str s2, [x1, #8]
    bl @789b20
    ldp x1, x30, [sp], #48
    ret

// 0053BFF8 28 Without the atlas keep native frames in gold, red or magenta. End before the 53C014 lift boundary.
    fmov s0, #1.0
    fmov s1, #0.625
    fmov s2, #0.125
    cmp w8, #4
    fcsel s1, s1, s2, lo
    fcsel s2, s0, s2, hi
    b @53bfdc
