#!/usr/bin/python3

import re
from pgdbpool import pool

config = {
    'db': {
        'host': 'localhost',
        'name': 'x0',
        'user': 'postgres',
        'pass': 'changeme',
        'ssl': 'disable',
        'connect_timeout': 30,
        'connection_retry_sleep': 1,
        'query_timeout': 30000,
        'session_tmp_buffer': 128
    },
    'groups': {
        'x0': {
            'connection_count': 3,
            'autocommit': True
        }
    }
}

pool.Connection.init(config)

text_id = None
text_group = None
text_value_de = None
text_value_en = None

sql_select_extension = '(%s, %s, %s, %s)'
sql_generate_extension = "('{}', '{}', '{}', '{}')"

sql_query = '\
INSERT INTO webui.text\
 (id, "group", value_de, value_en) \
VALUES\
 {};'

sql_query_select = sql_query.format(sql_select_extension)
sql_query_insert_gen = sql_query.format(sql_generate_extension)

sql_params = {}

with open('../../database/05-sys-static-text.sql', 'w') as fh_write:
    with open('../meta/text-data.json', 'r') as fh_read:
        with pool.Handler('x0') as db:
            for line in fh_read:
                res_id = re.search('^    "(.+)": {$', line)
                if res_id:
                    text_id = res_id.group(1)
                res_group = re.search('^ +"group": "(.+)",$', line)
                if res_group:
                    text_group = res_group.group(1)
                res_de = re.search('^ +"value_de": "(.+)",$', line)
                if res_de:
                    text_value_de = res_de.group(1)
                res_en = re.search('^ +"value_en": "(.+)"$', line)
                if res_en:
                    text_value_en = res_en.group(1)
                    print('text_id:{} group:{} text_de:{} text_en:{}'.format(
                        text_id, text_group, text_value_de, text_value_en
                    ))
                    try:
                        db.query(sql_query_select, (text_id, text_group, text_value_de, text_value_en,))
                    except Exception as e:
                        pass
                    text_value_de = text_value_de.replace("'", "''")
                    text_value_en = text_value_en.replace("'", "''")
                    fh_write.write(
                        sql_query_insert_gen.format(text_id, text_group, text_value_de, text_value_en)
                    )
                    fh_write.write('\n')
