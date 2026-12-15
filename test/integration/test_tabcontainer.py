import os
import json
import time
import pytest
import logging

from selenium import webdriver
from selenium.webdriver.common.by import By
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

    logger.info('selenium server url:{}'.format(selenium_server_url))

    wd = webdriver.Remote(
        command_executor=selenium_server_url,
        options=wd_options
    )

    config = {}
    config["timeout"] = 10
    config["driver"] = wd

    get_url = 'http://x0-app.x0.localnet/python/Index.py?appid=test_tabcontainer'

    logger.info('test (get) url:{}'.format(get_url))

    config["driver"].get(get_url)

    return config


class TestTabContainer:

    def test_tabcontainer(self, config):
        """Check if TabContainer is working as expected"""

        d = config["driver"]
        wait = WebDriverWait(d, config["timeout"])

        TabContainerID = 'TabContainer1'

        wait.until(EC.presence_of_element_located((By.ID, TabContainerID)))

        tab1_element = d.find_element(By.ID, "Tab1")
        tab2_element = d.find_element(By.ID, "Tab2")
        tab3_element = d.find_element(By.ID, "Tab3")
        tab4_element = d.find_element(By.ID, "Tab4")

        tab1_text_element = d.find_element(By.ID, "Tab1_Tab1Text")
        tab2_text_element = d.find_element(By.ID, "Tab2_Tab2Text")
        tab3_text_element = d.find_element(By.ID, "Tab3_Tab3Text")
        tab4_text_element = d.find_element(By.ID, "Tab4_Tab4Text")

        tab1_content_element = d.find_element(By.ID, "TabContainer1Ctnt_Tab1Content")
        tab2_content_element = d.find_element(By.ID, "TabContainer1Ctnt_Tab2Content")
        tab3_content_element = d.find_element(By.ID, "TabContainer1Ctnt_Tab3Content")
        tab4_content_element = d.find_element(By.ID, "TabContainer1Ctnt_Tab4Content")

        tab1_content_text_element = d.find_element(By.ID, "TabContainer1Ctnt_Tab1Content_SQLText1")
        tab2_content_text_element = d.find_element(By.ID, "TabContainer1Ctnt_Tab2Content_SQLText2")
        tab3_content_text_element = d.find_element(By.ID, "TabContainer1Ctnt_Tab3Content_SQLText3")
        tab4_content_text_element = d.find_element(By.ID, "TabContainer1Ctnt_Tab4Content_SQLText4")

        # Check tab text element values
        assert tab1_text_element.get_attribute("innerHTML") == 'Tab Nr.1' , "Incorrect tab text"
        assert tab2_text_element.get_attribute("innerHTML") == 'Tab Nr.2' , "Incorrect tab text"
        assert tab3_text_element.get_attribute("innerHTML") == 'Tab Nr.3' , "Incorrect tab text"
        assert tab4_text_element.get_attribute("innerHTML") == 'Tab Nr.4' , "Incorrect tab text"

        # Check tab content text element values
        assert tab1_content_text_element.get_attribute("innerHTML") == 'SQL-Text Nr.1' , "Incorrect tab content text"
        assert tab2_content_text_element.get_attribute("innerHTML") == 'SQL-Text Nr.2' , "Incorrect tab content text"
        assert tab3_content_text_element.get_attribute("innerHTML") == 'SQL-Text Nr.3' , "Incorrect tab content text"
        assert tab4_content_text_element.get_attribute("innerHTML") == 'SQL-Text Nr.4' , "Incorrect tab content text"

        # Check tab is selected by default
        logger.info("Checking if default tab has been selected correctly")
        assert tab2_content_element.is_displayed(), "Default tab does not display correctly."

        # Check working tab1
        logger.info("Click tab1.")
        tab1_element.click()
        assert tab1_content_element.is_displayed(), "Tab switching broken (#1)."
        assert tab2_content_element.is_displayed() == False, "Invalid, container (#2) is still displayed."
        assert tab3_content_element.is_displayed() == False, "Invalid, container (#3) is still displayed."
        assert tab4_content_element.is_displayed() == False, "Invalid, container (#4) is still displayed."

        # Check working tab2
        logger.info("Click tab2.")
        tab2_element.click()
        assert tab2_content_element.is_displayed(), "Tab switching broken (#2)."
        assert tab1_content_element.is_displayed() == False, "Invalid, container (#1) is still displayed."
        assert tab3_content_element.is_displayed() == False, "Invalid, container (#3) is still displayed."
        assert tab4_content_element.is_displayed() == False, "Invalid, container (#4) is still displayed."

        # Check working tab3
        logger.info("Click tab3.")
        tab3_element.click()
        assert tab3_content_element.is_displayed(), "Tab switching broken (#3)."
        assert tab1_content_element.is_displayed() == False, "Invalid, container (#1) is still displayed."
        assert tab2_content_element.is_displayed() == False, "Invalid, container (#2) is still displayed."
        assert tab4_content_element.is_displayed() == False, "Invalid, container (#4) is still displayed."

        # Check working tab4
        logger.info("Click tab4.")
        tab4_element.click()
        assert tab4_content_element.is_displayed(), "Tab switching broken (#4)."
        assert tab1_content_element.is_displayed() == False, "Invalid, container (#1) is still displayed."
        assert tab2_content_element.is_displayed() == False, "Invalid, container (#2) is still displayed."
        assert tab3_content_element.is_displayed() == False, "Invalid, container (#3) is still displayed."

        # Quit driver after test run has been finished
        d.quit()
