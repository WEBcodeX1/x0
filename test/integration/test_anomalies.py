import os
import json
import time
import pytest
import logging

from selenium import webdriver
from selenium.webdriver.common.by import By
from selenium.webdriver.common.keys import Keys
from selenium.webdriver.support.ui import WebDriverWait
from selenium.webdriver.support import expected_conditions as EC

logging.basicConfig(level=logging.DEBUG)
logger = logging.getLogger()

wd_options = webdriver.ChromeOptions()
wd_options.add_argument('ignore-certificate-errors')
wd_options.add_argument('headless')


@pytest.fixture(scope='module')
def config():

    selenium_server_url = 'http://selenium-server-local:4444'

    config = {}
    config["timeout"] = 3
    config["driver"] = webdriver.Remote(
        command_executor=selenium_server_url,
        options=wd_options
    )

    get_url = 'http://x0-app.x0.localnet/python/Index.py?appid=test_base'

    logger.info('test (get) url:{}'.format(get_url))

    config["driver"].get(get_url)

    config["ready_selector"] = "Test1" # selector to look for to declare DOM ready

    d, w = config["driver"], config["timeout"]
    wait = WebDriverWait(d, w)
    elem = wait.until(EC.presence_of_element_located((By.ID, config["ready_selector"])))

    return config


class TestObjectIDAnomalies:

    def test_suspicious_id_null(self, config):
        """Find suspicious ID names containing the string null"""

        elems = config["driver"].find_elements(By.XPATH, "//*[contains(@id,'null')]")
        assert len(elems) == 0, 'Elements with DOM ID "null" found indicating wrong ObjectID naming'

    def test_suspicious_id_undefined(self, config):
        """Find suspicious ID names containing the string undefined"""

        elems = config["driver"].find_elements(By.XPATH, "//*[contains(@id,'undefined')]")
        assert len(elems) == 0, 'Elements with DOM ID "undefined" found indicating wrong ObjectID naming'

        config["driver"].quit()
