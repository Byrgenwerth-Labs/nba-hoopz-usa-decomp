# ramfont.s -- Five by seven point patterns for the statistics display
# Each row runs from left to right. X marks a point, O leaves a space.

    .data
    .align 4
    .globl stat_ramfont
    .type stat_ramfont, @object
    .equ X, 255                 # our name
    .equ O, 0                   # our name
stat_ramfont:

    # ASCII 33 (!)
    .byte   O, O, X, O, O
    .byte   O, X, X, X, O
    .byte   O, X, X, X, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, O, O, O
    .byte   O, O, X, O, O

    # ASCII 34 (")
    .byte   X, X, O, X, X
    .byte   X, X, O, X, X
    .byte   X, O, O, X, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O

    # ASCII 35 (#)
    .byte   O, O, O, O, O
    .byte   O, X, O, X, O
    .byte   X, X, X, X, X
    .byte   O, X, O, X, O
    .byte   O, X, O, X, O
    .byte   X, X, X, X, X
    .byte   O, X, O, X, O

    # ASCII 36 ($)
    .byte   O, X, O, O, O
    .byte   O, X, X, X, O
    .byte   X, O, O, O, O
    .byte   O, X, X, O, O
    .byte   O, O, O, X, O
    .byte   X, X, X, O, O
    .byte   O, O, X, O, O

    # ASCII 37 (%)
    .byte   X, X, O, O, X
    .byte   X, X, O, O, X
    .byte   O, O, O, X, O
    .byte   O, O, X, O, O
    .byte   O, X, O, O, O
    .byte   X, O, O, X, X
    .byte   X, O, O, X, X

    # ASCII 38 (&)
    .byte   O, X, O, O, O
    .byte   X, O, X, O, O
    .byte   X, O, X, O, O
    .byte   O, X, O, O, O
    .byte   X, O, X, O, X
    .byte   X, O, O, X, O
    .byte   O, X, X, O, X

    # ASCII 39 (')
    .byte   O, X, X, O, O
    .byte   O, X, X, O, O
    .byte   O, X, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O

    # ASCII 40 (()
    .byte   O, O, X, O, O
    .byte   O, X, O, O, O
    .byte   O, X, O, O, O
    .byte   O, X, O, O, O
    .byte   O, X, O, O, O
    .byte   O, X, O, O, O
    .byte   O, O, X, O, O

    # ASCII 41 ())
    .byte   O, X, O, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, X, O, O, O

    # ASCII 42 (*)
    .byte   O, O, O, O, O
    .byte   O, X, O, X, O
    .byte   O, X, X, X, O
    .byte   X, X, X, X, X
    .byte   O, X, X, X, O
    .byte   O, X, O, X, O
    .byte   O, O, O, O, O

    # ASCII 43 (+)
    .byte   O, O, O, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   X, X, X, X, X
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, O, O, O

    # ASCII 44 (,)
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, X, X, O, O
    .byte   O, X, X, O, O

    # ASCII 45 (-)
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   X, X, X, X, X
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O

    # ASCII 46 (.)
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, X, X, O, O
    .byte   O, X, X, O, O

    # ASCII 47 (/)
    .byte   O, O, O, O, O
    .byte   O, O, O, O, X
    .byte   O, O, O, X, O
    .byte   O, O, X, O, O
    .byte   O, X, O, O, O
    .byte   X, O, O, O, O
    .byte   O, O, O, O, O

    # ASCII 48 (0)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, X, X
    .byte   X, O, X, O, X
    .byte   X, X, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O

    # ASCII 49 (1)
    .byte   O, O, X, O, O
    .byte   O, X, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, X, X, X, O

    # ASCII 50 (2)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   O, O, O, O, X
    .byte   O, O, X, X, O
    .byte   O, X, O, O, O
    .byte   X, O, O, O, O
    .byte   X, X, X, X, X

    # ASCII 51 (3)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   O, O, O, O, X
    .byte   O, X, X, X, O
    .byte   O, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O

    # ASCII 52 (4)
    .byte   O, O, O, X, O
    .byte   O, O, X, X, O
    .byte   O, X, O, X, O
    .byte   X, O, O, X, O
    .byte   X, X, X, X, X
    .byte   O, O, O, X, O
    .byte   O, O, O, X, O

    # ASCII 53 (5)
    .byte   X, X, X, X, X
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, X, X, X, O
    .byte   O, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O

    # ASCII 54 (6)
    .byte   O, O, X, X, O
    .byte   O, X, O, O, O
    .byte   X, O, O, O, O
    .byte   X, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O

    # ASCII 55 (7)
    .byte   X, X, X, X, X
    .byte   O, O, O, O, X
    .byte   O, O, O, X, O
    .byte   O, O, X, O, O
    .byte   O, X, O, O, O
    .byte   O, X, O, O, O
    .byte   O, X, O, O, O

    # ASCII 56 (8)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O

    # ASCII 57 (9)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, X
    .byte   O, O, O, O, X
    .byte   O, O, O, X, O
    .byte   O, X, X, O, O

    # ASCII 58 (:)
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, X, X, O, O
    .byte   O, X, X, O, O
    .byte   O, O, O, O, O
    .byte   O, X, X, O, O
    .byte   O, X, X, O, O

    # ASCII 59 (;)
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   O, X, X, O, O
    .byte   O, X, X, O, O
    .byte   O, O, O, O, O
    .byte   O, X, X, O, O
    .byte   O, X, X, O, O

    # ASCII 60 (<)
    .byte   O, O, O, X, O
    .byte   O, O, X, O, O
    .byte   O, X, O, O, O
    .byte   X, O, O, O, O
    .byte   O, X, O, O, O
    .byte   O, O, X, O, O
    .byte   O, O, O, X, O

    # ASCII 61 (=)
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   X, X, X, X, X
    .byte   O, O, O, O, O
    .byte   O, O, O, O, O
    .byte   X, X, X, X, X
    .byte   O, O, O, O, O

    # ASCII 62 (>)
    .byte   O, X, O, O, O
    .byte   O, O, X, O, O
    .byte   O, O, O, X, O
    .byte   O, O, O, O, X
    .byte   O, O, O, X, O
    .byte   O, O, X, O, O
    .byte   O, X, O, O, O

    # ASCII 63 (?)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   O, O, O, O, X
    .byte   O, O, X, X, O
    .byte   O, O, X, O, O
    .byte   O, O, O, O, O
    .byte   O, O, X, O, O

    # ASCII 64 (@)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, X, X, X
    .byte   X, O, X, O, X
    .byte   X, O, X, X, X
    .byte   X, O, O, O, O
    .byte   O, X, X, X, O

    # ASCII 65 (A)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, X, X, X, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X

    # ASCII 66 (B)
    .byte   X, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, X, X, X, O

    # ASCII 67 (C)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O

    # ASCII 68 (D)
    .byte   X, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, X, X, X, O

    # ASCII 69 (E)
    .byte   X, X, X, X, X
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, X, X, X, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, X, X, X, X

    # ASCII 70 (F)
    .byte   X, X, X, X, X
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, X, X, X, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O

    # ASCII 71 (G)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, O
    .byte   X, O, X, X, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, X

    # ASCII 72 (H)
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, X, X, X, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X

    # ASCII 73 (I)
    .byte   O, X, X, X, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, X, X, X, O

    # ASCII 74 (J)
    .byte   O, O, O, O, X
    .byte   O, O, O, O, X
    .byte   O, O, O, O, X
    .byte   O, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O

    # ASCII 75 (K)
    .byte   X, O, O, O, X
    .byte   X, O, O, X, O
    .byte   X, O, X, O, O
    .byte   X, X, O, O, O
    .byte   X, O, X, O, O
    .byte   X, O, O, X, O
    .byte   X, O, O, O, X

    # ASCII 76 (L)
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, X, X, X, X

    # ASCII 77 (M)
    .byte   X, O, O, O, X
    .byte   X, X, O, X, X
    .byte   X, O, X, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X

    # ASCII 78 (N)
    .byte   X, O, O, O, X
    .byte   X, X, O, O, X
    .byte   X, O, X, O, X
    .byte   X, O, O, X, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X

    # ASCII 79 (O)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O

    # ASCII 80 (P)
    .byte   X, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, X, X, X, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O

    # ASCII 81 (Q)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, X, O, X
    .byte   X, O, O, X, O
    .byte   O, X, X, O, X

    # ASCII 82 (R)
    .byte   X, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, X, X, X, O
    .byte   X, O, O, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X

    # ASCII 83 (S)
    .byte   O, X, X, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, O
    .byte   O, X, X, X, O
    .byte   O, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O

    # ASCII 84 (T)
    .byte   X, X, X, X, X
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O

    # ASCII 85 (U)
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, X, X, O

    # ASCII 86 (V)
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, O, X, O
    .byte   O, O, X, O, O

    # ASCII 87 (W)
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, X, O, X
    .byte   X, O, X, O, X
    .byte   X, O, X, O, X
    .byte   X, O, X, O, X
    .byte   O, X, O, X, O

    # ASCII 88 (X)
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, O, X, O
    .byte   O, O, X, O, O
    .byte   O, X, O, X, O
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X

    # ASCII 89 (Y)
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   X, O, O, O, X
    .byte   O, X, O, X, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O
    .byte   O, O, X, O, O

    # ASCII 90 (Z)
    .byte   X, X, X, X, O
    .byte   O, O, O, X, O
    .byte   O, O, X, O, O
    .byte   O, X, O, O, O
    .byte   X, O, O, O, O
    .byte   X, O, O, O, O
    .byte   X, X, X, X, O

    .align 4
