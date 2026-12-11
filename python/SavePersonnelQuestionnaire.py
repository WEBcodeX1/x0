import sys
import json

from StdoutLogger import logger


def application(environ, start_response):

    if environ['REQUEST_METHOD'].upper() == 'POST':

        start_response('200 OK', [('Content-Type', 'application/json; charset=UTF-8')])

        Result = { "Status": "OK" }
        yield bytes(json.dumps(Result), 'utf-8')
