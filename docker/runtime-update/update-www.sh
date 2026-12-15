#!/bin/bash

basedir="../.."
wwwdir="${basedir}/www"
pythondir="${basedir}/python"

for filename in ${wwwdir}/*.js; do
    docker cp ${filename} x0-app:/var/www/vhosts/x0/
done

docker cp ${pythondir}/Index.py x0-app:/var/www/vhosts/x0/python/
