import os
import json
import time
import pytest
import logging

from selenium import webdriver
from selenium.webdriver.common.by import By
from selenium.webdriver.common.keys import Keys
from selenium.webdriver.common.action_chains import ActionChains
from selenium.webdriver.support.ui import WebDriverWait
from selenium.webdriver.support.ui import Select
from selenium.webdriver.support import expected_conditions as EC

logging.basicConfig(level=logging.DEBUG)
logger = logging.getLogger()

wd_options = webdriver.ChromeOptions()
wd_options.add_argument('ignore-certificate-errors')
#wd_options.add_argument('headless')


@pytest.fixture(scope='module')
def config():

    selenium_server_url = 'http://selenium-server-local:4444'

    wd = webdriver.Remote(
        command_executor=selenium_server_url,
        options=wd_options
    )

    wd.set_window_size(1024, 3000)

    config = {}
    config["timeout"] = 3
    config["driver"] = wd
    config["base_url"] = 'http://x0-app.x0.localnet/python/Index.py'

    return config


class TestListNavigation:
    """Test x0-object type List pagination"""

    def test_list1(self, config):
        """Test Navigation with 15 SQL data rows, list RowCont: 4"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=test_list_navigation'.format(config["base_url"])

        logger.info('testing list1 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)

        # Wait for body tag
        elem = wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

        # Check body has children
        assert len(d.find_elements(By.TAG_NAME, "body")) > 0, "Test failed loading DOM"

        nav_button = wait.until(EC.presence_of_element_located((By.ID, "TestList1PaginationMainRowBtRight")))
        nav_button.click()
        nav_button = wait.until(EC.presence_of_element_located((By.ID, "TestList1PaginationMainRowBtRight")))
        nav_button.click()
        nav_button = wait.until(EC.presence_of_element_located((By.ID, "TestList1PaginationMainRowBtRight")))
        nav_button.click()

        e1 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col1_r14")))
        e2 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col2_r14")))

        assert e1.get_attribute("innerHTML") == 'col1-15' , "Column value mismatch"
        assert e2.get_attribute("innerHTML") == 'col2-15' , "Column value mismatch"

    def test_list2(self, config):
        """Test Navigation with 40 SQL data rows, list RowCont: 3"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=test_list_navigation'.format(config["base_url"])

        logger.info('testing list2 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)

        # Wait for body tag
        elem = wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

        # Check body has children
        assert len(d.find_elements(By.TAG_NAME, "body")) > 0, "Test failed loading DOM"

        nav_button_right = wait.until(EC.presence_of_element_located((By.ID, "TestList2PaginationMainRowBtRight")))
        nav_button_right.click()

        nav_button9 = wait.until(EC.presence_of_element_located((By.ID, "TestList2PaginationMainRowBtPageItem9")))
        nav_button9.click()

        e1 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList2_col1_r25")))
        e2 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList2_col2_r26")))

        assert e1.get_attribute("innerHTML") == 'col1-26' , "Column value mismatch"
        assert e2.get_attribute("innerHTML") == 'col2-27' , "Column value mismatch"

    def test_list3(self, config):
        """Test Navigation with 50 SQL data rows, list RowCont: 5"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=test_list_navigation'.format(config["base_url"])

        logger.info('testing list3 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)

        # Wait for body tag
        elem = wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

        # Check body has children
        assert len(d.find_elements(By.TAG_NAME, "body")) > 0, "Test failed loading DOM"

        nav_button = wait.until(EC.presence_of_element_located((By.ID, "TestList3PaginationMainRowBtRight")))
        nav_button.click()
        nav_button = wait.until(EC.presence_of_element_located((By.ID, "TestList3PaginationMainRowBtRight")))
        nav_button.click()
        nav_button = wait.until(EC.presence_of_element_located((By.ID, "TestList3PaginationMainRowBtRight")))
        nav_button.click()
        nav_button = wait.until(EC.presence_of_element_located((By.ID, "TestList3PaginationMainRowBtRight")))
        nav_button.click()
        nav_button = wait.until(EC.presence_of_element_located((By.ID, "TestList3PaginationMainRowBtRight")))
        nav_button.click()
        nav_button = wait.until(EC.presence_of_element_located((By.ID, "TestList3PaginationMainRowBtRight")))
        nav_button.click()
        nav_button = wait.until(EC.presence_of_element_located((By.ID, "TestList3PaginationMainRowBtRight")))
        nav_button.click()

        # Quit driver after test run has been finished
        d.quit()
