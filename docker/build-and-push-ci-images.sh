#!/usr/bin/env bash
set -euo pipefail

repo_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
workspace_dir="$(dirname "$repo_dir")"
cd "$workspace_dir"

version="$(dpkg-parsechangelog -l "$repo_dir/debian/changelog" -SVersion)"
version="${version#*:}"
cp "$repo_dir/docker/apt-config/apt-sources.list" "$repo_dir/docker/tmp/apt-sources.list"
printf "export PSQL_x0_PWD='ci-only'\n" > "$repo_dir/docker/tmp/environment-app.sh"
printf "export PSQL_x0_PWD='ci-only'\nexport PSQL_ROOT_PWD='ci-only'\n" > "$repo_dir/docker/tmp/environment-db.sh"

images=(x0-app x0-db x0-db-install x0-db-install-tpl x0-test x0-test-github x0-msg-server x0-static)
for image in "${images[@]}"; do
  args=()
  case "$image" in
    x0-db) args+=(--build-arg "DB_DEB_FILE=x0-db_${version}_all.deb") ;;
    x0-test-github) args+=(--build-arg "APP_DEB_FILE=x0-test_${version}_all.deb") ;;
    x0-static) ;;
    *) args+=(--build-arg "APP_DEB_FILE=${image}_${version}_all.deb") ;;
  esac
  docker build --progress=plain \
    --label "org.opencontainers.image.source=${GITHUB_SERVER_URL}/${GITHUB_REPOSITORY}" \
    "${args[@]}" -f "$repo_dir/docker/${image}.dockerfile" \
    -t "ghcr.io/webcodex1/${image}:${IMAGE_TAG}" "$workspace_dir"
done

for image in "${images[@]}"; do
  docker push "ghcr.io/webcodex1/${image}:${IMAGE_TAG}"
done
