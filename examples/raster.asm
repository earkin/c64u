; Raster bars: four coloured bars gliding over the whole picture, borders included.
; Press SPACE to go back to BASIC.
;
; Build it and run it on the C64U:  make run P=raster

first   = 40            ; the bars move between these raster lines
last    = 246
colours = $c000         ; one colour for each raster line
phase   = $fb           ; position in the sine table, moves one step per frame
source  = $fc           ; position in the bar colours

* = $0801
        .word (+), 10                           ; 10 SYS start
        .null $9e, format("%d", start)
+       .word 0

start   sei
        lda $d020
        pha
        lda $d011
        and #$7f
        pha
        and #$6f        ; screen off: the border colour then fills the whole picture,
        sta $d011       ; and the VIC takes no time from the CPU
        lda #0
        sta $d020
        sta phase

; Work out the colour of every line for this frame.
frame   lda #0
        sta source
        ldx #first
-       sta colours,x
        sta colours+(last-first)/2,x
        inx
        cpx #first+(last-first)/2
        bne -

nextbar lda source      ; each bar is 16 steps along the sine from the one before
        clc
        adc phase
        tay
        ldx sine,y
        ldy source
-       lda bars,y
        sta colours,x
        inx
        iny
        tya
        and #15
        bne -
        sty source
        cpy #size(bars)
        bne nextbar
        inc phase

; Show them, changing the colour at the start of each line.
-       bit $d011       ; wait for the bottom of the picture,
        bpl -
-       bit $d011       ; then for the top of the next one
        bmi -
        ldx #first
        lda colours,x
line    cpx $d012
        bne line
        sta $d020
        inx
        lda colours,x
        cpx #last
        bne line

        lda #$7f        ; SPACE pressed?
        sta $dc00
        lda $dc01
        and #$10
        bne frame

-       lda $dc01       ; wait until it is released
        and #$10
        beq -
        pla
        sta $d011
        pla
        sta $d020
        cli
        rts

bars    .block
        .byte 9, 9, 2, 2, 8, 10, 15, 1, 1, 15, 10, 8, 2, 2, 9, 9        ; red
        .byte 11, 11, 5, 5, 5, 13, 13, 1, 1, 13, 13, 5, 5, 5, 11, 11    ; green
        .byte 6, 6, 6, 4, 14, 14, 3, 1, 1, 3, 14, 14, 4, 6, 6, 6        ; blue
        .byte 9, 9, 8, 8, 7, 7, 7, 1, 1, 7, 7, 7, 8, 8, 9, 9            ; yellow
        .bend

sine    .byte trunc(138.5 + 90 * sin(range(256) * rad(360.0 / 256)))    ; top line of a bar
