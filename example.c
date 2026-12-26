/* example.c - a small program for the SQLite library.
   gcc -I/usr/local/include -o example example.c /usr/local/lib/libsqlite3.a -lsocket -lm */
#include <stdio.h>
#include "sqlite3.h"

static int show(void *unused, int n, char **value, char **name)
{
	int i;
	for (i = 0; i < n; i++)
		printf("%s%s", i ? "  " : "", value[i] ? value[i] : "NULL");
	printf("\n");
	return 0;
}

int main()
{
	sqlite3 *db;
	char *err = 0;

	printf("SQLite %s\n", sqlite3_libversion());
	if (sqlite3_open("example.db", &db) != SQLITE_OK) {
		printf("cannot open example.db: %s\n", sqlite3_errmsg(db));
		return 1;
	}
	if (sqlite3_exec(db,
	    "DROP TABLE IF EXISTS stock;"
	    "CREATE TABLE stock(part TEXT, qty INTEGER, price REAL);"
	    "INSERT INTO stock VALUES('BOLT', 5000000000, 0.12), ('NUT', 250, 1.5);"
	    "SELECT part, qty / 7, round(qty * price, 2), floor(price) FROM stock ORDER BY part;"
	    "PRAGMA integrity_check;", show, 0, &err) != SQLITE_OK) {
		printf("error: %s\n", err);
		sqlite3_free(err);
		return 1;
	}
	sqlite3_close(db);
	return 0;
}
