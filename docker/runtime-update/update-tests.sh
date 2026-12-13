#!/bin/bash

basedir="../.."
testdir="${basedir}/test/integration/config"

for dirname in ${testdir}/*; do
    sqldir="${dirname}/sql"
    staticdir="${dirname}/static"
    basedirname=`basename ${dirname}`
    for filename in ${sqldir}/*.sql; do
        PGPASSWORD=changeme psql -U postgres -h 127.0.0.1 -d x0 -f ${filename}
    done
    docker cp ${staticdir}/menu.json x0-app:/var/www/vhosts/x0/test/${basedirname}/
    docker cp ${staticdir}/object.json x0-app:/var/www/vhosts/x0/test/${basedirname}/
    docker cp ${staticdir}/skeleton.json x0-app:/var/www/vhosts/x0/test/${basedirname}/
done
