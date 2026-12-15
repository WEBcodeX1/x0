FROM ubuntu:26.04

ARG DEBIAN_FRONTEND=noninteractive

ARG APP_DEB_FILE=x0-db-install-tpl_1.0_all.deb

COPY ./x0/docker/tmp/apt-sources.list /etc/apt/sources.list
COPY ./x0/docker/tmp/environment-db.sh ./environment.sh

COPY ./$APP_DEB_FILE ./

RUN rm /var/lock
RUN mkdir -p /var/lock/

RUN apt-get -qq update -y

RUN TZ="Europe/Berlin" apt-get -qq install -y tzdata locales

RUN apt-get -qq install -y ./$APP_DEB_FILE

CMD [ "/var/lib/x0/app-setup/bin/kubernetes-setup-db.sh" ]

LABEL org.opencontainers.image.source=https://ghcr.io/webcodex1/x0-db-install-tpl:latest
LABEL org.opencontainers.image.description="x0 Docker Container Image - Kubernetes Database Install Template"
LABEL org.opencontainers.image.maintainer="Claus Prüfer"
LABEL org.opencontainers.image.licenses=AGPL-3.0-or-later
