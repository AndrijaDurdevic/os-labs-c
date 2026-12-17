# Operating Systems labs (C, POSIX)

Lab assignments for the *Operating Systems* (Operacijski sustavi) course at the Faculty of Science,
University of Zagreb (2023): the last two labs of the course. Written in C for Linux, using POSIX threads
(pthreads), a mutex-based monitor, signals, a named pipe and a simulated block disk.

Each lab is in its own directory. The first commit for each lab is the code as I submitted it; later commits
contain only small bug fixes, each described in its commit message.

Identifiers, comments and program messages are in Croatian. Each lab also has a short `readme.txt`
(in Croatian) with a sample run.

## Lab 3: worker threads, mutex and a named pipe (`lab3/`)

- Several worker threads take the next number under a `pthread_mutex` (the monitor) and append its square
  to `obradi.txt`; file access is in `datoteke.c`.
- An input thread reads numbers from standard input, and a network thread reads them from the named pipe
  `mreza` (e.g. `echo 42 > mreza` from another terminal); both make the workers continue from that number.
- A control thread draws a random number from 0 to 90 every 2 seconds; when it is between 4 and 30 it
  becomes the requested number of threads and extra worker threads are created.
- `SIGUSR1` prints the number being processed, `SIGTERM` saves the state to `status.txt` and stops,
  `SIGINT` stops without saving; after an interrupted run the program continues from the last square in
  `obradi.txt`.

## Lab 4: a simulated file system (`lab4/`)

A small file system on top of a simulated disk of 16 blocks of 512 bytes, kept in memory:

- a file table of 16 descriptors (name, size, file pointer, read/write mode, list of disk blocks),
- `otvori_datoteku` opens an existing file or creates a new one for writing,
- `zapisi` writes at the file pointer and takes free disk blocks as the file grows,
- `procitaj` reads from the file pointer across block boundaries.

`lab4.c` is an interactive test: enter a file name, then `p` to write a text a given number of times or `c`
to read the whole file back (in chunks of 10 characters); `kraj` exits. Opening a file again puts the file
pointer at its start, so writing overwrites from the beginning. The disk starts empty on every run.

## Building and running

Requires Linux (or WSL), `gcc` and `make`.

```sh
make            # builds both labs
make clean      # runs "make obrisi" in every lab
```

Each lab can also be built and run from its directory:

```sh
cd lab3 && make pokreni        # also creates the named pipe "mreza"
echo 42 > lab3/mreza           # from another terminal: continue from 42
kill -USR1 <pid>               # print the current number
kill -TERM <pid>               # save the state and stop; Ctrl+C stops without saving

cd lab4 && make pokreni        # interactive
cd lab4 && make pokreni-test   # runs the scenario from ispitno-pokretanje.txt
```

Lab 3 keeps its state in `status.txt` and `obradi.txt` in the current directory; delete them to start from
scratch.

## Known issues

These are left as they were written:

- Lab 3: if standard input is closed or contains something other than a number, the input thread loops
  without waiting (`scanf` does not consume the bad input).
- Lab 3: after `SIGTERM` the program saves its state, but unless the signal interrupted the input
  thread it exits only after one more line of input.
- Lab 3: the requested number of threads can only grow. Workers that should stop compare `*id` (always
  `id[0]`) instead of their own index, and the indices of worker threads are never set. The condition
  variable `red` is initialised but not used.
- Lab 4: files are never closed (`zatvori_datoteku` is not called), and the "already open" check
  `kazaljka > -1` compares an unsigned `size_t`, so it is always false. A non-numeric repeat count leaves
  `koliko_puta` uninitialised, and end of input without `kraj` makes the program loop.
- The signal handlers call functions that are not async-signal-safe (`printf`, `fopen`).

## Credits

The `sigaction` set-up in lab 3 and the Makefiles are based on examples provided by the course.
In lab 4, `disk.c`, `disk.h` and the Makefile are provided by the course unchanged, and `datoteke.h`,
`datoteke.c` and `lab4.c` were completed from the course template.
