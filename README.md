# SQLite for SCO OpenServer 5

A complete SQL database that keeps everything in one ordinary file. There is no server to run and nothing to set up, so it suits shell scripts, reports and small applications.

This is SQLite 3.55.0 (package 3.55.0a), packaged by SCO Expert and tested on OpenServer 5.0.5, 5.0.6 and 5.0.7. It needs nothing else installed.

**[Download SQLite 3.55.0](https://github.com/scoexpert/SQLite-for-SCO-OpenServer-5/releases/latest)** · [More SCO OpenServer 5 binaries](https://scoexpert.com/guides/sco-openserver-5-binaries/)

## Install

Our 3.55.0 package is updated by the commands below. If you have our SQLite 3.39.4, move it aside first, or the package will refuse to install:

```sh
mv /usr/local/bin/sqlite3 /usr/local/bin/sqlite3-3.39.4
mv /usr/local/include/sqlite3.h /usr/local/include/sqlite3-3.39.4.h
```

As root, in an empty directory on the SCO machine, download the package with [our curl](https://github.com/scoexpert/curl-for-SCO-OpenServer-5):

```sh
/usr/local/bin/curl -LO https://github.com/scoexpert/SQLite-for-SCO-OpenServer-5/releases/download/v3.55.0a/sqlite-3.55.0a-vols.tar.gz
```

Or download it on another machine and copy it over. Then, in the same directory:

```sh
gunzip -c sqlite-3.55.0a-vols.tar.gz | tar xf -
/etc/custom -i -z `pwd`/sqlite-3.55.0a-vols -p Scoexpert:SQLITE
/etc/custom -v strict -p Scoexpert:SQLITE
/usr/local/bin/sqlite3 -version
```

The third command should report 0 discrepancies, and the last one should show 3.55.0. If it doesn't, the reason is in `/var/adm/sqlite-ccs.log`.

## Use it

Start it with the name of a database file. If the file isn't there, it is created:

```sh
/usr/local/bin/sqlite3 stock.db
```

```sql
CREATE TABLE stock(part TEXT, qty INTEGER, price REAL);
INSERT INTO stock VALUES('BOLT', 500, 0.12), ('NUT', 250, 0.05), ('HINGE', 40, 3.75);
SELECT part, qty, qty * price AS value FROM stock ORDER BY value DESC;
```

```
+-------+-----+-------+
| part  | qty | value |
+-------+-----+-------+
| HINGE |  40 | 150.0 |
| BOLT  | 500 |  60.0 |
| NUT   | 250 |  12.5 |
+-------+-----+-------+
```

`.help` lists its commands and `.quit` leaves.

It is just as useful in a shell script:

```sh
PATH=/usr/local/bin:$PATH; export PATH

# load a CSV file, skipping its heading line
sqlite3 stock.db ".import --csv --skip 1 stock.csv stock"

# write a report that opens in Excel
sqlite3 -csv -header stock.db "SELECT * FROM stock ORDER BY part;" > report.csv

# use an answer in the script
low=`sqlite3 stock.db "SELECT count(*) FROM stock WHERE qty < 100;"`
echo "$low parts are low"

# make a safe copy, even while the database is in use
sqlite3 stock.db ".backup backup.db"
```

The database file is the same on every system. You can copy it to Linux or Windows and open it there, or the other way round.

The manual is plain text: `more /opt/K/Scoexpert/SQLITE/3.55.0a/share/doc/sqlite/sqlite3.txt`

## Use it from C programs

The package includes the library and its header. Use GCC, because SCO's own `cc` can't read the header. GCC 2.95.3 and 3.4.6 were tested on 5.0.7.

```sh
gcc -I/usr/local/include -o example example.c /usr/local/lib/libsqlite3.a -lsocket -lm
./example
```

[example.c](example.c) is a small program to start from. SQLite becomes part of your program, so the finished program runs on machines without this package.

## What 3.55.0a corrects

Our first 3.55.0 package gave the SQL functions `sin()`, `cos()` and `tan()` the wrong sign for about a quarter of the angles above 100 radians. The fault is in OpenServer's own maths library, so this package brings its own versions of them, and of powers. If you built a C program with our `libsqlite3.a`, link it again.

## What's new since 3.39.4

- Four years of fixes, including one for a rare fault that could damage databases using write-ahead logging (WAL)
- Installs with `custom`, and tested on 5.0.5 as well as 5.0.6 and 5.0.7
- A library that C programs can be built with
- Results at the terminal are shown in a table
- `string_agg(part, ', ' ORDER BY part)` joins values in order, and `concat()` works as in other databases

## Good to know

- **2 GB limit:** a database can't grow past 2 GB, the largest file OpenServer allows. SQLite then reports `disk I/O error` and undoes that change. What was already in the database stays intact.
- **Quotes:** put text in single quotes, `'BOLT'`. The `sqlite3` command no longer accepts double quotes for text, so check older scripts.
- **Where to keep databases:** on the machine's own disks, not on NFS.
- **Several programs at once** can use the same database. One writes at a time, and another that tries gets `database is locked`. Start with `sqlite3 -cmd ".timeout 5000"` to wait up to five seconds instead.
- **Not included:** command history and line editing, loadable extensions, and threads.
- **Earlier version:** [SQLite 3.39.4](https://github.com/scoexpert/SQLite-for-SCO-OpenServer-5/releases/tag/v3.39.4) is still available.

## Remove

```sh
/etc/custom -p Scoexpert:SQLITE -r
```

Your databases are not touched.

## Tested

SQLite's own tests were run on all three versions, including its simulated crashes and disk errors. The few differences came from OpenServer's 2 GB limit, rounding of decimals, or the test programs themselves.

## Source

The source is SQLite's own [sqlite-autoconf-3550000.tar.gz](https://www.sqlite.org/2026/sqlite-autoconf-3550000.tar.gz), with one small change so that tables on screen use characters every SCO terminal can show, and with corrected maths functions. The changes, and how it was built, are in [sco](sco).

## Licence

SQLite is in the [public domain](https://www.sqlite.org/copyright.html): free to use for any purpose. The corrected maths functions come from musl, under the [MIT licence](sco/maths/MUSL.txt).
