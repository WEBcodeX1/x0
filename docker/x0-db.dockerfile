FROM ubuntu:26.04

ARG DEBIAN_FRONTEND=noninteractive

ARG DB_DEB_FILE=x0-db_1.0_all.deb

COPY ./x0/docker/tmp/apt-sources.list /etc/apt/sources.list
COPY ./x0/docker/tmp/environment-db.sh ./environment.sh

COPY ./x0/docker/scripts/start-postgresql.sh /root/start-postgresql.sh
COPY ./$DB_DEB_FILE ./

RUN rm /var/lock
RUN mkdir -p /var/lock/

RUN apt-get -qq update -y

RUN TZ="Europe/Berlin" apt-get -qq install -y tzdata locales

RUN apt-get -qq install -y ./$DB_DEB_FILE

CMD /root/start-postgresql.sh

EXPOSE 5432

LABEL org.opencontainers.image.source=https://ghcr.io/webcodex1/x0-db:latest
LABEL org.opencontainers.image.description="x0 Docker Container Image - Database Component"
LABEL org.opencontainers.image.maintainer="Claus Prüfer"
LABEL org.opencontainers.image.licenses=AGPL-3.0-or-later
