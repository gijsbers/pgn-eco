# pgn-eco

`pgn-eco` adds, checks and updates opening codes in chess game files. These
files use PGN, a text format for recording chess games. An ECO code, such as
`B32`, identifies a group of openings.

The program reads the opening moves and compares them with an ECO opening
book. It can work on one file or a collection of files, and it keeps the
original PGN content outside the ECO tags it changes.

## Is pgn-eco right for you?

Use it when you want to check or maintain ECO codes in PGN collections while
keeping comments, variations and other game text intact. It is designed for
large files as well as small ones: processing is streamed, and worker threads
are selected automatically for larger workloads.

Different opening books and classification programs can assign different
codes to the same game. `pgn-eco` uses the book you select, handles openings
played through different move orders, and reports unresolved choices instead
of guessing. Its tests and comparisons with other classifiers provide
evidence about compatibility and consistent behavior; they cannot establish
one universally correct ECO label for every game.

An exact move-order match is strongest. If two lines use the same moves in a
different order, pgn-eco favors the reference needing the fewest move-order
swaps. It also treats positions differently when an en-passant capture is
actually legal in one but not the other. If these clues do not separate the
candidates, it reports the result as ambiguous.

Earlier full-database comparisons found high compatibility with stored ECO
labels and with another classifier using the same book. Such comparisons are
evidence of consistent behavior, not independent proof of one correct ECO
answer. The [validation report](eco-classification-validation.md) explains
the datasets, results and limits of that evidence.

`pgn-eco` is an opening classifier, not a full game validator. It checks legal
moves on the main line only while they can affect the opening result. If it
encounters an illegal or ambiguous move, or an analytical null move, it stops
reconstructing positions and reports the finding. A unique code from the legal
prefix can still be used, provided the prefix reached a meaningful non-root
opening position. The original move text is preserved and is never repaired.
`--check` returns status 1 for the finding; output modes can write the prefix
code and return status 0 when file processing succeeds. Moves in variations
and moves beyond the proven opening search boundary are not fully validated.
Use a PGN validation tool when you need complete game validation.

The move reader also accepts a few noncanonical spellings when they identify
exactly one legal move. For example, a pawn capture without its source file is
accepted only when exactly one legal pawn can capture onto that square.

## Choose what to do

| Task | What it does |
| --- | --- |
| `--check` | Reports how existing ECO tags compare with the selected book. It never changes the PGN files. |
| `--output FILE` | Recalculates tags and writes all input games to a new combined file. |
| `--fill-missing --output FILE` | Adds a missing tag or replaces one unsupported value when a unique result is available. Supported ECO3/ECO4 tags and games with duplicate ECO tags are left unchanged. |

For output modes, `--output-dir DIR` writes one new file per input. Use
`--in-place` only when you want to replace the input files themselves. A
unique classification is not always possible, so some games may remain
unchanged or unclassified.

New output files are not allowed to overwrite existing files. The original
inputs are unchanged unless you explicitly choose `--in-place`. Outside ECO
tag lines that are deliberately changed, the original PGN bytes are
preserved.

## Try it

Open a terminal, go to the pgn-eco project directory, and build the program:

```sh
make
```

From that directory, use `./pgn-eco`. If it is installed on your system, use
`pgn-eco` instead. To run the regression tests, use `make test`.

Install the standard opening books once. This needs an internet connection;
checking and classifying games works offline afterward.

```sh
./pgn-eco --update-books
```

Check a file without changing it:

```sh
./pgn-eco --check games.pgn
```

Create a newly classified copy. Choose an output name that does not already
exist:

```sh
./pgn-eco --output games-classified.pgn games.pgn
```

Fill missing or unsupported tags in a separate copy:

```sh
./pgn-eco --fill-missing --output games-completed.pgn games.pgn
```

For more than one input, list the files in the order you want them processed.
The shell expands wildcards, for example `games-*.pgn`. See the manpage for
separate output files, standard output, in-place processing and their safety
rules.

## ECO3 and ECO4

The normal mode uses three-character codes such as `B32` and the Lichess
opening book. With `--mode 4`, the program can use Scid's four-character
codes, such as `A41e`. `--update-books` installs both books. You can also
provide your own book:

```sh
./pgn-eco --mode 4 --eco-book /path/to/scid.eco --check games.pgn
```

An explicit `--eco-book FILE` is the only book used for that run. Without
it, `PGN_ECO_BOOK` or the installed default is used. Books can differ in the
openings they cover and in the codes they assign. Mode 4 may return a
three-character code when that result is better supported than an available
four-character match. Five-character ECO codes are not supported.

In both modes, pgn-eco compares the game's effective move depth with each
reference line. A match is eligible when the game has reached at least the
reference depth and is no more than six half-moves beyond it. An exact four-ply
cycle that returns to the same legal position reduces effective depth by four
plies. Among equally deep matches, a position inside such a completed cycle
loses priority to one outside it; move-history evidence then helps resolve
transpositions. This describes the selected book's classification policy, not
a universal ECO taxonomy or a full-game legality check.

## Learn more

- Run `./pgn-eco --help` for a quick option list.
- Read [`man/pgn-eco.1`](man/pgn-eco.1) or `man pgn-eco` for full command
  syntax, output modes, safety details, environment settings and exit codes.
- Read [`docs/technical-notes.md`](docs/technical-notes.md) for how position
  matching, transpositions and classification comparisons work.

## License

The pgn-eco program and project-authored documentation are licensed under GNU
GPL version 3; see `COPYRIGHT` and `LICENSE`. Test data and other third-party
materials may have separate terms listed in `THIRD_PARTY_NOTICES.md`.
