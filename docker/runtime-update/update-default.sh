#!/bin/bash

basedir="../.."
staticdir="${basedir}/static/meta"

docker cp ${staticdir}/menu.json x0-app:/var/www/vhosts/x0/static/
docker cp ${staticdir}/object.json x0-app:/var/www/vhosts/x0/static/
docker cp ${staticdir}/skeleton.json x0-app:/var/www/vhosts/x0/static/
