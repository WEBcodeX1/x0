#/bin/sh

chown -R postgres:postgres /var/lib/postgresql/18/main/
chown -R postgres:postgres /var/run/postgresql/

su -c "/usr/lib/postgresql/18/bin/postgres -D /var/lib/postgresql/18/main" postgres
