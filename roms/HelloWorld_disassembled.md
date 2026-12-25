; --- Wait for PPU warmup (2 VBlanks) ---
$8000: 2C 02 20   BIT $2002        ; Clear VBlank flag
$8003: 2C 02 20   BIT $2002        ; Poll PPUSTATUS ($2002)
$8006: 10 FB      BPL $8003        ; Loop until bit 7 (VBlank) is set
$8008: 2C 02 20   BIT $2002        ; Poll PPUSTATUS ($2002)
$800B: 10 FB      BPL $8008        ; Wait for second VBlank

; --- Set background palette ($3F00-$3F01) ---
$800D: 2C 02 20   BIT $2002        ; Reset PPUADDR write latch
$8010: A9 3F      LDA #$3F
$8012: 8D 06 20   STA $2006        ; PPUADDR high byte = $3F
$8015: A9 00      LDA #$00
$8017: 8D 06 20   STA $2006        ; PPUADDR low byte  = $00 ($3F00)
$801A: A9 0F      LDA #$0F
$801C: 8D 07 20   STA $2007        ; PPUDATA: backdrop color = black ($0F)
$801F: A9 20      LDA #$20
$8021: 8D 07 20   STA $2007        ; PPUDATA: palette color 1 = white ($20)

; --- Clear nametable 0 ($2000) with space tile ($20) ---
$8024: 2C 02 20   BIT $2002        ; Reset PPUADDR write latch
$8027: A9 20      LDA #$20
$8029: 8D 06 20   STA $2006        ; PPUADDR high byte = $20
$802C: A9 00      LDA #$00
$802E: 8D 06 20   STA $2006        ; PPUADDR low byte  = $00 ($2000)
$8031: A9 20      LDA #$20         ; Tile $20 (ASCII space)
$8033: A0 04      LDY #$04         ; Outer loop: 4 pages
$8035: A2 F0      LDX #$F0         ; Inner loop: 240 bytes (4 * 240 = 960 tiles)
$8037: 8D 07 20   STA $2007        ; Write space tile to PPUDATA
$803A: CA         DEX
$803B: D0 FA      BNE $8037        ; Loop inner 240 times
$803D: 88         DEY
$803E: D0 F5      BNE $8035        ; Loop outer 4 times

; --- Write "Hello, World!" to nametable at $2108 (row 8, col 8) ---
$8040: A2 00      LDX #$00         ; String index = 0
$8042: A0 0D      LDY #$0D         ; Character count = 13
$8044: 2C 02 20   BIT $2002        ; Reset PPUADDR write latch
$8047: A9 21      LDA #$21
$8049: 8D 06 20   STA $2006        ; PPUADDR high byte = $21
$804C: A9 08      LDA #$08
$804E: 8D 06 20   STA $2006        ; PPUADDR low byte  = $08 ($2108)
$8051: BD 73 80   LDA $8073,X      ; Load character from string table
$8054: E8         INX              ; Advance string index
$8055: 8D 07 20   STA $2007        ; Write tile index to PPUDATA
$8058: 88         DEY              ; Decrement remaining count
$8059: D0 F6      BNE $8051        ; Loop until all 13 bytes are written

; --- Reset scroll & turn on background rendering ---
$805B: 2C 02 20   BIT $2002        ; Reset PPUSCROLL write latch
$805E: A9 00      LDA #$00
$8060: 8D 05 20   STA $2005        ; PPUSCROLL X = 0
$8063: 8D 05 20   STA $2005        ; PPUSCROLL Y = 0
$8066: A9 00      LDA #$00
$8068: 8D 00 20   STA $2000        ; PPUCTRL: NMI off, pattern table $0000
$806B: A9 0A      LDA #$0A
$806D: 8D 01 20   STA $2001        ; PPUMASK: show background + leftmost 8px

; --- Infinite loop ---
$8070: 4C 70 80   JMP $8070        ; Halt CPU here

; --- Data region ($8073 - $807F) ---
$8073: 48 65 6C 6C 6F 2C 20 57 6F 72 6C 64 21   .db "Hello, World!"
