#!/bin/bash

basedir="../.."
exampledir="${basedir}/example"
databasedir="${basedir}/database"

PGPASSWORD=changeme psql -U postgres -h 127.0.0.1 -d x0 -c "DELETE FROM webui.text"
PGPASSWORD=changeme psql -U postgres -h 127.0.0.1 -d x0 -c "DELETE FROM system.config"

PGPASSWORD=changeme psql -U postgres -h 127.0.0.1 -d x0 -f ${databasedir}/03-insert-sys-config.sql
PGPASSWORD=changeme psql -U postgres -h 127.0.0.1 -d x0 -f ${databasedir}/04-sys-text.sql

for dirname in ${exampledir}/*; do
    sqldir="${dirname}/sql"
    staticdir="${dirname}/static"
    basedirname=`basename ${dirname}`
    for filename in ${sqldir}/*.sql; do
        PGPASSWORD=changeme psql -U postgres -h 127.0.0.1 -d x0 -f ${filename}
    done
    docker cp ${staticdir}/menu.json x0-app:/var/www/vhosts/x0/examples/${basedirname}/
    docker cp ${staticdir}/object.json x0-app:/var/www/vhosts/x0/examples/${basedirname}/
    docker cp ${staticdir}/skeleton.json x0-app:/var/www/vhosts/x0/examples/${basedirname}/
done
