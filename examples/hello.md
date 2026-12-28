# hello.bas

The smallest example: a three-line BASIC program that clears the screen, prints two lines of text and changes the colours. Use it to check that building and running work.

```powershell
make run P=hello    # builds it and runs it on the C64U, which resets the C64
```

## How it works

| Line | What it does |
|---|---|
| 10 | `CHR$(147)` is the C64's "clear screen" character. The `;` keeps the text after it on the same line. |
| 20 | Changes two colours by writing to the video chip's memory. `53280` is the border (5 is green) and `53281` is the background (0 is black). |
| 30 | Prints the second line of text. |

The colours stay after the program ends. Press **RUN/STOP + RESTORE** to get the normal ones back.

## From text to a program

A C64 doesn't store BASIC as plain text, so [build-prg.ps1](../build-prg.ps1) converts it. This is how `hello.prg` starts:

| Bytes | Meaning |
|---|---|
| `01 08` | Load address, `$0801`, where BASIC programs begin. The low byte comes first. |
| `28 08` | Address of the next BASIC line, `$0828` |
| `0A 00` | Line number, 10 |
| `99` | The keyword `PRINT`, stored as a single byte |
| `20` | A space |
| `C7` | The keyword `CHR$` |
| `28 31 34 37 29` ... | The rest of the line as characters: `(147)` and so on |

Each line ends with a `00` byte, and the program ends with two more.

## Things to try

- Change the 5 and the 0 in line 20 to other colours, from 0 to 15.
- Add `40 GOTO 30` to print the last line for ever. Press **RUN/STOP** to stop it.
