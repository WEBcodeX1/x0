import re
import os
import json

import DB
import DBMapping
from pgdbpool import pool

import POSTData

pool.Connection.init(DB.config)


def application(environ, start_response):

    if environ['REQUEST_METHOD'].upper() == 'POST':

        upload_path = '/tmp'

        try:
            Result = {}
            RawData = POSTData.Environment.getPOSTData(environ)

            splitted = RawData.split(bytes('\r\n', 'utf-8'))

            separator_line = splitted[0]
            separator_end_line = separator_line + bytes('--', 'utf-8')
            separator_line_nrs = []
            separator_data = []

            processing_seperators = []
            processing_metadata = []
            processing_index_end = []
            processing_content_disposition = []

            #Result['seperator'] = separator_line
            #Result['separator_data'] = separator_data

            line_nr = 0
            for line in splitted:
                if line == separator_line or line == separator_end_line:
                    separator_line_nrs.append(line_nr)
                line_nr += 1

            for i in range(0, len(separator_line_nrs)-1):
                line_nr = separator_line_nrs[i]
                processing_seperators.append(line_nr)
                section_type = None
                content_disposition = splitted[line_nr+1].split(bytes(';', 'utf-8'))
                try:
                    content_type = splitted[line_nr+2]
                except Exception as e:
                    content_type = None

                if content_type is not None and len(content_type) == 0:
                    section_type = 'variable'
                    start_add = 3
                else:
                    section_type = 'file'
                    start_add = 4

                start = line_nr + start_add
                index_end = separator_line_nrs.index(line_nr)+1

                try:
                    m = re.search(b'Content-Disposition: (.+)$', content_disposition[0])
                    content_disposition_type = m.group(1).decode('utf-8')
                except Exception as e:
                    content_disposition_type = None

                try:
                    m_name = re.search(b'name="(.+)"$', content_disposition[1])
                    name = m_name.group(1).decode('utf-8')
                except Exception as e:
                    name = None

                try:
                    m_filename = re.search(b'filename="(.+)"$', content_disposition[2])
                    filename = m_filename.group(1).decode('utf-8')
                except Exception as e:
                    filename = None

                if section_type == 'file':
                    end_substract = 0
                if section_type == 'variable':
                    end_substract = 0

                end = separator_line_nrs[index_end]-end_substract

                meta_data = {}
                meta_data['type'] = section_type
                meta_data['content_type'] = content_type
                meta_data['content_disposition'] = content_disposition_type
                meta_data['position'] = (start, end)
                meta_data['name'] = name
                meta_data['filename'] = filename

                separator_data.append(meta_data)
                processing_metadata.append(meta_data)
                processing_index_end.append(index_end)
                processing_content_disposition.append(content_disposition)

            #Result['separator_line_nrs'] = str(separator_line_nrs)
            #Result['processing_seperators'] = str(processing_seperators)
            #Result['processing_index_end'] = str(processing_index_end)
            #Result['processing_content_disposition'] = str(processing_content_disposition)
            #Result['processing_metadata'] = str(processing_metadata)
            #Result['processed'] = 'ok'

            for element in separator_data:
                if element['type'] == 'file':
                    write_file = upload_path + '/' + element['filename']
                    with open(write_file, 'wb') as fh:
                        for i in range(element['position'][0], element['position'][1]):
                            if i == element['position'][1]-1:
                                write_bytes = splitted[i]
                            else:
                                write_bytes = splitted[i] + b'\r\n'
                            fh.write(write_bytes)

            start_response('200 OK', [('Content-Type', 'application/json; charset=UTF-8')])

        except Exception as e:
            Result['error'] = True
            Result['exception_id'] = type(e).__name__
            Result['exception'] = "{0}".format(e)

            start_response('500 Internal Server Error', [('Content-Type', 'application/json; charset=UTF-8')])

        yield bytes(json.dumps(Result), 'utf-8')
