# proc.s -- Save and resume a process on the EE

    .text
    .set noreorder
    .align 3

# ================
# SetJumpPS2
# Save s0-s7, fp, sp, ra and all 32 floating point registers in the buffer at a0
# ================
    .globl SetJumpPS2
    .ent SetJumpPS2
SetJumpPS2:
    sw      $16, 0($4)
    sw      $17, 4($4)
    sw      $18, 8($4)
    sw      $19, 12($4)
    sw      $20, 16($4)
    sw      $21, 20($4)
    sw      $22, 24($4)
    sw      $23, 28($4)
    sw      $30, 32($4)
    sw      $29, 36($4)
    sw      $31, 40($4)

    swc1    $f0, 44($4)
    swc1    $f1, 48($4)
    swc1    $f2, 52($4)
    swc1    $f3, 56($4)
    swc1    $f4, 60($4)
    swc1    $f5, 64($4)
    swc1    $f6, 68($4)
    swc1    $f7, 72($4)
    swc1    $f8, 76($4)
    swc1    $f9, 80($4)
    swc1    $f10, 84($4)
    swc1    $f11, 88($4)
    swc1    $f12, 92($4)
    swc1    $f13, 96($4)
    swc1    $f14, 100($4)
    swc1    $f15, 104($4)
    swc1    $f16, 108($4)
    swc1    $f17, 112($4)
    swc1    $f18, 116($4)
    swc1    $f19, 120($4)
    swc1    $f20, 124($4)
    swc1    $f21, 128($4)
    swc1    $f22, 132($4)
    swc1    $f23, 136($4)
    swc1    $f24, 140($4)
    swc1    $f25, 144($4)
    swc1    $f26, 148($4)
    swc1    $f27, 152($4)
    swc1    $f28, 156($4)
    swc1    $f29, 160($4)
    swc1    $f30, 164($4)
    swc1    $f31, 168($4)

    daddu   $2, $0, $0
    jr      $31
    nop
    .end SetJumpPS2

# ================
# LongJumpPS2
# Resume at the saved return address with a1 as the result, even when it is zero
# ================
    .globl LongJumpPS2
    .ent LongJumpPS2
LongJumpPS2:
    lw      $16, 0($4)
    lw      $17, 4($4)
    lw      $18, 8($4)
    lw      $19, 12($4)
    lw      $20, 16($4)
    lw      $21, 20($4)
    lw      $22, 24($4)
    lw      $23, 28($4)
    lw      $30, 32($4)
    lw      $29, 36($4)
    lw      $31, 40($4)

    lwc1    $f0, 44($4)
    lwc1    $f1, 48($4)
    lwc1    $f2, 52($4)
    lwc1    $f3, 56($4)
    lwc1    $f4, 60($4)
    lwc1    $f5, 64($4)
    lwc1    $f6, 68($4)
    lwc1    $f7, 72($4)
    lwc1    $f8, 76($4)
    lwc1    $f9, 80($4)
    lwc1    $f10, 84($4)
    lwc1    $f11, 88($4)
    lwc1    $f12, 92($4)
    lwc1    $f13, 96($4)
    lwc1    $f14, 100($4)
    lwc1    $f15, 104($4)
    lwc1    $f16, 108($4)
    lwc1    $f17, 112($4)
    lwc1    $f18, 116($4)
    lwc1    $f19, 120($4)
    lwc1    $f20, 124($4)
    lwc1    $f21, 128($4)
    lwc1    $f22, 132($4)
    lwc1    $f23, 136($4)
    lwc1    $f24, 140($4)
    lwc1    $f25, 144($4)
    lwc1    $f26, 148($4)
    lwc1    $f27, 152($4)
    lwc1    $f28, 156($4)
    lwc1    $f29, 160($4)
    lwc1    $f30, 164($4)
    lwc1    $f31, 168($4)

    bne     $5, $0, _LongJumpPS2_jmp
    nop
_LongJumpPS2_jmp:
    daddu   $2, $5, $0
    jr      $31
    nop
    .end LongJumpPS2
