#!/usr/bin/python3

import json
import logging
import subprocess

logging.basicConfig(level=logging.DEBUG)
logger = logging.getLogger()

container_name = 'selenium-server-local'

cmd = 'docker stop {}'.format(container_name)
subprocess.run(cmd.split())
cmd = 'docker container prune -f'
subprocess.run(cmd.split())

cmd = [
    'docker',
    'run',
    '-d',
    '--name',
    container_name,
    '--net',
    'x0-connect',
    '--ip',
    '172.20.0.40',
    '--shm-size=1024m'
]

cmd.append('--add-host=x0-app.x0.localnet:172.20.0.10')
cmd.append('selenium/standalone-chrome:latest')

logger.debug('docker cmd:{}'.format(cmd))

res = subprocess.run(cmd, capture_output=True)
