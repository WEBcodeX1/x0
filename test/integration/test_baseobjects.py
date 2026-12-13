import os
import json
import time
import pytest
import logging

from selenium import webdriver
from selenium.webdriver.common.by import By
from selenium.webdriver.common.keys import Keys
from selenium.webdriver.support.ui import Select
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

    config["json"] = {}
    with open("integration/config/basic/static/object.json") as fh:
        config["json"]["object"] = json.load(fh)

    d, w = config["driver"], config["timeout"]
    wait = WebDriverWait(d, w)

    elem = wait.until(
        EC.presence_of_element_located(
            (By.ID, "Test1")
        )
    )

    return config


def wait_element_check_value(element_tuple, config):

        element_id = element_tuple[0]
        element_value = element_tuple[1]

        el = WebDriverWait(config["driver"], config["timeout"]).until(
            EC.presence_of_element_located(
                (By.ID, element_id)
            )
        )

        assert el.text == element_value


class TestBaseObjectExistance:

    def test_first_internal_server_error(self, config):
        """After a fresh container restart (especially on kubernetes) the 'x0-app' application
           server may raise an Internal Server Error. This empty test prevents further tests from
           failing."""
        time.sleep(1)

    def test_buttons(self, config):
        """Check if button elements exist and corresponsing class attributes are set correctly"""
        d = config["driver"]

        elem = WebDriverWait(d, config["timeout"]).until(
            EC.presence_of_element_located(
                (By.ID, "Button1_Button1SQLText")
            )
        )

        el = d.find_element(By.ID, "Button1")
        val = el.get_attribute("class")
        assert val == config["json"]["object"]["Button1"]["Attributes"]["Style"], "CSS class differs from JSON config."

        el = d.find_element(By.ID, "ButtonInternal1")
        val = el.get_attribute("class")
        assert val == config["json"]["object"]["Button1"]["Attributes"]["Style"], "CSS class differs from JSON config."

    def test_formfields(self, config):
        """Check if formfield elements render correctly"""
        d = config["driver"]
        wait = WebDriverWait(d, config["timeout"])

        elem = wait.until(EC.presence_of_element_located(
            (By.ID, "FormFieldList1FormField1")
        ))

        elem = wait.until(EC.presence_of_element_located(
            (By.ID, "FormFieldList1FormFieldPulldown1")
        ))

        el = d.find_element(By.ID, "FormFieldList1FormField1")
        val = el.get_attribute("class")
        assert val == config["json"]["object"]["FormField1"]["Attributes"]["Style"], "CSS class differs from JSON config."

        el = d.find_element(By.ID, "FormFieldList1FormFieldPulldown1")
        val = el.get_attribute("class")
        assert val == config["json"]["object"]["FormFieldPulldown1"]["Attributes"]["Style"], "CSS class differs from JSON config."

    def test_sqltext(self, config):
        """Check if SQLText elements render correctly"""
        d = config["driver"]
        wait = WebDriverWait(d, config["timeout"])
        elem = wait.until(EC.presence_of_element_located(
            (By.ID, "Test1_SQLText1")
        ))

        el = d.find_element(By.ID, "Test1_SQLText1")
        val = el.get_attribute("class")
        assert val == config["json"]["object"]["SQLText1"]["Attributes"]["Style"], "CSS class differs from JSON config."

    def test_list(self, config):
        """Check if list element has been rendered correctly"""
        d = config["driver"]
        wait = WebDriverWait(d, config["timeout"])
        elem = wait.until(EC.presence_of_element_located(
            (By.ID, "List1")
        ))

        el = d.find_element(By.ID, "List1")
        val = el.get_attribute("class")
        assert val == config["json"]["object"]["List1"]["Attributes"]["Style"], "CSS class differs from JSON config."

        d = config["driver"]
        wait = WebDriverWait(d, config["timeout"])
        elem = wait.until(EC.presence_of_element_located(
            (By.ID, "List1idHeaderCtr")
        ))

        d = config["driver"]
        wait = WebDriverWait(d, config["timeout"])
        elem = wait.until(EC.presence_of_element_located(
            (By.ID, "List1col1HeaderCtr")
        ))

        d = config["driver"]
        wait = WebDriverWait(d, config["timeout"])
        elem = wait.until(EC.presence_of_element_located(
            (By.ID, "List1col2HeaderCtr")
        ))

    def test_pulldown(self, config):
        """Check if pulldown element contains sub-elements"""
        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)
        elem = wait.until(EC.presence_of_element_located((By.ID, "FormFieldList1FormFieldPulldown1")))
        options = d.find_elements(By.CSS_SELECTOR, "#FormFieldList1FormFieldPulldown1 > *")
        assert len(options) == 3, "Pulldown option count misatch."

    def test_dynpulldown(self, config):
        """Check if dynpulldown element contains sub-elements"""
        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)
        elem = wait.until(EC.presence_of_element_located((By.ID, "FormFieldList1FormFieldDynPulldown1")))
        options = d.find_elements(By.CSS_SELECTOR, "#FormFieldList1FormFieldDynPulldown1 > *")
        assert len(options) == 6, "Pulldown option count misatch."

    def test_fileupload(self, config):
        """Check if fileupload element has been rendered correctly"""
        d = config["driver"]
        wait = WebDriverWait(d, config["timeout"])
        elem = wait.until(EC.presence_of_element_located(
            (By.ID, "FileUpload1")
        ))


class TestBaseObjectDetails:

    def test_list(self, config):
        """Check if list service connector exists"""
        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)
        elem = wait.until(
            EC.presence_of_element_located(
                (By.ID, "Test1_ServiceConnector1")
            )
        )

        # check list child elements
        rows = d.find_elements(By.CSS_SELECTOR, "#List1 > *")
        assert len(rows) == 11, "Table row count mismatch."

    def test_elements(self, config):
        """Check if given elements exist with corresponding innerHtml text"""

        elements = [
            ('FormFieldList1FormField1Label', 'Test Form Label'),
            ('Test1_SQLText1', 'Test SQLText object'),
            ('List1idHeaderDisplayText', 'Column ID'),
            ('List1col1HeaderDisplayText', 'Column 1'),
            ('List1col2HeaderDisplayText', 'Column 2'),
            ('TC_List1_id_r0', '1'),
            ('TC_List1_col1_r0', 'row1-1'),
            ('TC_List1_col2_r0', 'row1-2'),
            ('TC_List1_id_r4', '5'),
            ('TC_List1_col1_r4', 'row5-1'),
            ('TC_List1_col2_r4', 'row5-2'),
            ('TC_List1_id_r9', '10'),
            ('TC_List1_col1_r9', 'row10-1'),
            ('TC_List1_col2_r9', 'row10-2')
        ]

        for element_tuple in elements:
            wait_element_check_value(element_tuple, config)

    def test_pulldown_options(self, config):
        """Check pulldown option values"""
        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)

        pd1 = wait.until(
            EC.presence_of_element_located(
                (By.ID, "FormFieldList1FormFieldPulldown1")
            )
        )

        Select(pd1).select_by_value('null')
        Select(pd1).select_by_value('10')
        Select(pd1).select_by_value('20')

        pd2 = wait.until(
            EC.presence_of_element_located(
                (By.ID, "FormFieldList1FormFieldDynPulldown1")
            )
        )

        Select(pd2).select_by_value('null')
        Select(pd2).select_by_value('Value1')
        Select(pd2).select_by_value('Value2')
        Select(pd2).select_by_value('Value3')
        Select(pd2).select_by_value('Value4')
        Select(pd2).select_by_value('Value5')

        # Quit driver after test run has been finished
        config["driver"].quit()
