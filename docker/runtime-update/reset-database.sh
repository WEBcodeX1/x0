#!/bin/bash

PGPASSWORD=changeme psql -U postgres -h 127.0.0.1 -d x0 -c "DELETE FROM webui.text"
PGPASSWORD=changeme psql -U postgres -h 127.0.0.1 -d x0 -c "DELETE FROM system.config"
