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
wd_options.add_argument('headless')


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


class TestExamples:
    """Test x0-framework examples"""

    def test_example1_add_object_table_column(self, config):
        """Test example1: add FileUpload object type to List column"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example1'.format(config["base_url"])

        logger.info('testing example1, url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)

        # Wait for body element
        wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

        # Check body element has children
        assert len(d.find_elements(By.TAG_NAME, "body")) > 0, "Example1 failed to load basic DOM structure"

        nav_button_id = "TestList1PaginationMainRowBtRight"

        wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col1_r0")))
        wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col1_r2")))
        wait.until(EC.presence_of_element_located((By.ID, nav_button_id)))

        file_input = d.find_element(By.ID, "TC_TestList1_col2_r0SelectButton")
        file_input.send_keys("./README.md")
        d.find_element(By.ID, "TC_TestList1_col2_r0BtnStartUpload").click()

        wait.until(EC.presence_of_element_located((By.ID, nav_button_id)))

        nav_button = d.find_element(By.ID, nav_button_id)
        nav_button.click()

        file_input = d.find_element(By.ID, "TC_TestList1_col2_r4SelectButton")
        file_input.send_keys("./README.md")
        d.find_element(By.ID, "TC_TestList1_col2_r4BtnStartUpload").click()

    def test_example2_basic_menu_screen(self, config):
        """Test example2: basic navigation between 2 menu links"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example2'.format(config["base_url"])

        logger.info('testing example2, url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)

        # Wait for body element
        wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

        # Check body element has children
        assert len(d.find_elements(By.TAG_NAME, "body")) > 0, "Example2 failed to load basic DOM structure"

        nav_button_id = "TestList1PaginationMainRowBtRight"

        wait.until(EC.presence_of_element_located((By.ID, "Link1")))
        wait.until(EC.presence_of_element_located((By.ID, "Link2")))
        wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_0")))
        wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_19")))
        wait.until(EC.presence_of_element_located((By.ID, nav_button_id)))

        row1_element_page1 = d.find_element(By.ID, "TR_TestList1_0")
        row1_element_page1.click()

        row1_class = row1_element_page1.get_attribute("class")
        assert row1_class == "bg-secondary bg-opacity-50", "Incorrect row hiliting."

        nav_button = d.find_element(By.ID, nav_button_id)
        nav_button.click()

        row2_element_page2 = d.find_element(By.ID, "TR_TestList1_10")
        row2_element_page2.click()

        row2_class = row2_element_page2.get_attribute("class")
        assert row2_class == "bg-secondary bg-opacity-50", "Incorrect row hiliting."

        link2_button = d.find_element(By.ID, "Link2")
        link2_button.click()

    def test_example4_list_detail_switch_screen(self, config):
        """Test example4: trigger backend data reload on context menu invocation,
        additionally switch screen and display data loaded from backend service."""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example4'.format(config["base_url"])

        logger.info('testing example4, url: {}'.format(get_url))
        d.get(get_url)

        nav_button_id = "TestList1PaginationMainRowBtRight"

        wait = WebDriverWait(d, w)
        wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))
        wait.until(EC.presence_of_element_located((By.ID, "Screen1_TestList1Connector")))
        wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_9")))
        wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_19")))
        wait.until(EC.presence_of_element_located((By.ID, nav_button_id)))

        form_connector = wait.until(EC.presence_of_element_located((By.ID, "Screen2_TestFormfields1Connector")))
        assert form_connector.is_displayed() == False, "Form connector must be hidden on init."

        button_link1 = wait.until(EC.presence_of_element_located((By.ID, "Link1")))
        button_link2 = wait.until(EC.presence_of_element_located((By.ID, "Link2")))

        nav_button = d.find_element(By.ID, nav_button_id)
        nav_button.click()

        row_10 = wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_10")))

        actions = ActionChains(d)
        actions.context_click(row_10).perform()

        elem = wait.until(EC.presence_of_element_located((By.ID, "CtMenuTestList1")))
        ctmenu_edit = wait.until(EC.presence_of_element_located((By.ID, "CtMenuTestList1ItemDisplay1")))
        ctmenu_edit.click()

        form1 = wait.until(EC.presence_of_element_located((By.ID, "TestFormfields1Formfield1")))
        form2 = wait.until(EC.presence_of_element_located((By.ID, "TestFormfields1Formfield2")))
        form3 = wait.until(EC.presence_of_element_located((By.ID, "TestFormfields1Formfield3")))

        progress_element = wait.until(EC.presence_of_element_located((By.ID, "ProgressTestFormfields1Connector_ProgressBar")))

        while progress_element.get_attribute("innerHTML") != '100%':
            time.sleep(0.1)

        assert form1.get_attribute('value') == "11", "Form value must be 11."
        assert form2.get_attribute('value') == "row11-1", "Form value incorrect, must be row11-1."
        assert form3.get_attribute('value') == "row11-2", "Form value incorrect, must be row11-2."

        button_link1.click()

        row_11 = wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_11")))

        actions = ActionChains(d)
        actions.context_click(row_11).perform()

        elem = wait.until(EC.presence_of_element_located((By.ID, "CtMenuTestList1")))
        ctmenu_edit = wait.until(EC.presence_of_element_located((By.ID, "CtMenuTestList1ItemDisplay1")))
        ctmenu_edit.click()

        form1 = wait.until(EC.presence_of_element_located((By.ID, "TestFormfields1Formfield1")))
        form2 = wait.until(EC.presence_of_element_located((By.ID, "TestFormfields1Formfield2")))
        form3 = wait.until(EC.presence_of_element_located((By.ID, "TestFormfields1Formfield3")))

        progress_element = wait.until(EC.presence_of_element_located((By.ID, "ProgressTestFormfields1Connector_ProgressBar")))

        while progress_element.get_attribute("innerHTML") != '100%':
            time.sleep(0.1)

        assert form1.get_attribute('value') == "12", "Form value must be 12."
        assert form2.get_attribute('value') == "row12-1", "Form value must be row12-1."
        assert form3.get_attribute('value') == "row12-2", "Form value must be row12-2."

    def test_example5_enhanced_form(self, config):
        """Test example5: advanced FormfieldList features, validation and List as
        datacontainer"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example5'.format(config["base_url"])

        logger.info('testing example5 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)
        wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))
        wait.until(EC.presence_of_element_located((By.ID, "HostingNewHostsSelectedUser")))

        add_dns_rec_button = wait.until(EC.presence_of_element_located((By.ID, "HostingNewHostAddHostButton")))

        add_dns_rec_button.click()

        form_record_name = wait.until(EC.presence_of_element_located((By.ID, "HostingNewHostRecordRecordName")))
        form_record_type = wait.until(EC.presence_of_element_located((By.ID, "HostingNewHostRecordRecordType")))
        form_record_value = wait.until(EC.presence_of_element_located((By.ID, "HostingNewHostRecordRecordValue")))
        form_record_ttl = wait.until(EC.presence_of_element_located((By.ID, "HostingNewHostRecordRecordTTL")))
        form_record_prio = wait.until(EC.presence_of_element_located((By.ID, "HostingNewHostRecordRecordPriority")))

        form_record_name_class = form_record_name.get_attribute("class")
        assert "border-danger" in form_record_name_class.split(), "Wrong CSS class on record name element."

        form_record_name.send_keys("host1")
        Select(form_record_type).select_by_value("A")
        form_record_value.send_keys("87.45.23.45")

        add_dns_rec_button.click()

        form_record_name.send_keys("host2")
        Select(form_record_type).select_by_value("A")
        form_record_value.send_keys("87.45.23.46")

        add_dns_rec_button.click()

        form_record_name.send_keys("mx01")
        Select(form_record_type).select_by_value("MX")
        form_record_value.send_keys("87.45.23.47")
        form_record_ttl.send_keys("3600")
        form_record_prio.send_keys("10")

        add_dns_rec_button.click()

        form_record_name.send_keys("mx02")
        Select(form_record_type).select_by_value("MX")
        form_record_value.send_keys("87.45.23.48")
        form_record_ttl.send_keys("3600")
        form_record_prio.send_keys("20")

        add_dns_rec_button.click()

        form_record_name.send_keys("mx03")
        Select(form_record_type).select_by_value("MX")
        form_record_value.send_keys("mx02")
        form_record_ttl.send_keys("0")
        form_record_prio.send_keys("0")
        Select(form_record_type).select_by_value("CNAME")

        add_dns_rec_button.click()

        form_record_name.send_keys("www")
        Select(form_record_type).select_by_value("CNAME")
        form_record_value.send_keys("host1")

        add_dns_rec_button.click()

    def test_example6_screen_overlay(self, config):
        """Test example6: modal overlay"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example6'.format(config["base_url"])

        logger.info('testing example6 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)
        wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

        link_overlay_open = wait.until(EC.presence_of_element_located((By.ID, "LinkOverlay")))
        link_overlay_open.click()

        tab_2 = wait.until(EC.presence_of_element_located((By.ID, "TabContainer1")))
        overlay_close = wait.until(EC.presence_of_element_located((By.ID, "ScreenOverlayCloseButton")))

        tab_2.click()
        overlay_close.click()

    def test_example7_list_objectdata_grid(self, config):
        """Test example7: List grid view functionality in combination with
        form column objects"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example7'.format(config["base_url"])

        logger.info('testing example7 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)
        elem = wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

        bt1 = wait.until(EC.presence_of_element_located((By.ID, "TestList1PaginationMainRowBtRight")))

        cb1 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col1_r0")))
        cb2 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col1_r1")))
        cb3 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col1_r2")))
        cb4 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col1_r3")))

        assert cb1.is_selected(), "Checkbox1 must be checked"
        assert cb2.is_selected(), "Checkbox2 must be checked"
        assert cb3.is_selected() == False, "Checkbox3 must not be checked"
        assert cb4.is_selected() == False, "Checkbox4 must not be checked"

        bt2 = wait.until(EC.presence_of_element_located((By.ID, "TestList1PaginationMainRowBtRight")))
        bt2.click()

        sel1 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col3_r4")))
        sel2 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col3_r5")))
        sel3 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col3_r6")))
        sel4 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col3_r7")))

        assert Select(sel1).first_selected_option.get_attribute('value') == '30', "Selected value must be 30"
        assert Select(sel2).first_selected_option.get_attribute('value') == '10', "Selected value must be 10"
        assert Select(sel3).first_selected_option.get_attribute('value') == '30', "Selected value must be 30"
        assert Select(sel4).first_selected_option.get_attribute('value') == '30', "Selected value must be 30"

        bt3 = wait.until(EC.presence_of_element_located((By.ID, "TestList1PaginationMainRowBtRight")))
        bt3.click()

        ip1 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col4_r8")))
        ip2 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col4_r9")))
        ip3 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col4_r10")))
        ip4 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col4_r11")))

        assert ip1.get_attribute('value') == 'row9-4', "Value must be row9-4"
        assert ip2.get_attribute('value') == 'row10-4', "Value must be row10-4"
        assert ip3.get_attribute('value') == 'row11-4', "Value must be row11-4"
        assert ip4.get_attribute('value') == 'row12-4', "Value must be row12-4"

        bt4 = wait.until(EC.presence_of_element_located((By.ID, "TestList1PaginationMainRowBtRight")))
        bt4.click()

        cb5 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col1_r12")))
        cb6 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col1_r13")))
        cb7 = wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_col1_r14")))

        assert cb5.is_selected() == False, "Checkbox1 must not be checked"
        assert cb6.is_selected() == False, "Checkbox3 must not be checked"
        assert cb7.is_selected() == False, "Checkbox4 must not be checked"

    def test_example8_multi_tabcontainer(self, config):
        """Test example8: nested tab containers"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example8'.format(config["base_url"])

        logger.info('testing example8 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)
        wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

        tab1 = wait.until(EC.presence_of_element_located((By.ID, "Tab1")))
        tab1.click()

        tab2 = wait.until(EC.presence_of_element_located((By.ID, "Tab2")))
        tab2.click()

    def test_example9_bootstrap_rowspan(self, config):
        """Test example9: rowspan and colspan table syntax"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example9'.format(config["base_url"])

        logger.info('testing example9 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)
        wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

    def test_example10_net_messages(self, config):
        """Test example10: network messaging / data exchange between sessions"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example10'.format(config["base_url"])

        logger.info('testing example10 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)
        elem = wait.until(EC.presence_of_element_located((By.CSS_SELECTOR, "body")))

        assert len(d.find_elements(By.TAG_NAME, "body")) > 0, "Example10 failed to load"

    def test_example11_object_instances(self, config):
        """Test example11: object instancing (declarative only)"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example11'.format(config["base_url"])

        logger.info('testing example11 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)
        elem = wait.until(EC.presence_of_element_located((By.CSS_SELECTOR, "body")))

        assert len(d.find_elements(By.TAG_NAME, "body")) > 0, "Example11 failed to load"

    def test_example12_list_dyn_radio(self, config):
        """Test example12: dynamic radio button in List column"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example12'.format(config["base_url"])

        logger.info('testing example12 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)
        elem = wait.until(EC.presence_of_element_located((By.CSS_SELECTOR, "body")))

        row1_radio1 = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r00-root")))
        row1_add = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r000ColBtn")))
        row1_input = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r000InputText")))
        row1_input.send_keys('input1');

        row1_add.click()
        row1_add.click()
        row1_add.click()

        wait.until(EC.presence_of_element_located((By.ID, "TC_TestList1_colradiolist_r0_TC_TestList1_colradiolist_r0ErrorContainer")))

        row1_radio2 = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r01-root")))
        row1_input2 = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r011InputText")))
        row1_input2.send_keys('input2');
        row1_remove1 = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r011ColBtn")))

        row1_remove1.click();

        row2_radio1 = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r10-root")))
        row2_add = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r100ColBtn")))
        row2_input = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r100InputText")))
        row2_input.send_keys('input3');

        row2_add.click()
        row2_add.click()

        row2_radio2 = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r11-root")))
        row2_input2 = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r111InputText")))
        row2_input2.send_keys('input4');
        row2_remove1 = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r111ColBtn")))

        row2_remove1.click();

        nav3_button = wait.until(EC.presence_of_element_located((By.ID, "TestList1PaginationMainRowBtPageItem3")))
        nav3_button.click()

        row3_radio1 = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r100-root")))
        row3_add = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r1000ColBtn")))
        row3_input = wait.until(EC.presence_of_element_located((By.ID, "CtrRowTC_TestList1_colradiolist_r1000InputText")))
        row3_input.send_keys('input1');

        row3_add.click()
        row3_add.click()
        row3_add.click()

    def test_example13_copy_paste(self, config):
        """Test example13: copy/paste functionality"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example13'.format(config["base_url"])

        logger.info('testing example13 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)
        wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

        ctxt_get_id = "CtMenuTestList1ItemDisplay1"
        ctxt_set_id = "CtMenu_FormlistSetDataItemDisplay2"

        row1 = wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_0")))
        row2 = wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_1")))
        row3 = wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_2")))
        row9 = wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_9")))

        actions = ActionChains(d)
        actions.context_click(row3).perform()

        ctxt_menu_get = wait.until(EC.presence_of_element_located((By.ID, ctxt_get_id)))
        ctxt_menu_get.click()

        dst_tab = wait.until(EC.presence_of_element_located((By.ID, "Tab2")))
        dst_tab.click()

        dstform = wait.until(EC.presence_of_element_located((By.ID, "FormlistSetData")))

        actions = ActionChains(d)
        actions.context_click(dstform).perform()

        ctxt_menu_set = wait.until(EC.presence_of_element_located((By.ID, ctxt_set_id)))
        ctxt_menu_set.click()

        col1 = wait.until(EC.presence_of_element_located((By.ID, "FormlistSetDatacol1")))
        col2 = wait.until(EC.presence_of_element_located((By.ID, "FormlistSetDatacol2")))
        col3 = wait.until(EC.presence_of_element_located((By.ID, "FormlistSetDatacol3")))
        col4 = wait.until(EC.presence_of_element_located((By.ID, "FormlistSetDatacol4")))

        assert col1.is_selected() == False, "Checkbox must not be checked"
        assert col2.get_attribute("value") == 'row3-2', "Value must be row3-2"
        assert Select(col3).first_selected_option.get_attribute('value') == '20', "Selected value must be 20"
        assert col4.get_attribute("value") == 'row3-4', "Value must be row3-4"

        src_tab = wait.until(EC.presence_of_element_located((By.ID, "Tab1")))
        src_tab.click()

        nav2_button = wait.until(EC.presence_of_element_located((By.ID, "TestList1PaginationMainRowBtRight")))
        nav2_button.click()

        row10 = wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_10")))
        row11 = wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_11")))
        row12 = wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_12")))
        row14 = wait.until(EC.presence_of_element_located((By.ID, "TR_TestList1_14")))

        actions = ActionChains(d)
        actions.context_click(row14).perform()

        ctxt_menu_get = wait.until(EC.presence_of_element_located((By.ID, ctxt_get_id)))
        ctxt_menu_get.click()

        dst_tab = wait.until(EC.presence_of_element_located((By.ID, "Tab2")))
        dst_tab.click()

        dstform = wait.until(EC.presence_of_element_located((By.ID, "FormlistSetData")))

        actions = ActionChains(d)
        actions.context_click(dstform).perform()

        ctxt_menu_set = wait.until(EC.presence_of_element_located((By.ID, ctxt_set_id)))
        ctxt_menu_set.click()

        col1 = wait.until(EC.presence_of_element_located((By.ID, "FormlistSetDatacol1")))
        col2 = wait.until(EC.presence_of_element_located((By.ID, "FormlistSetDatacol2")))
        col3 = wait.until(EC.presence_of_element_located((By.ID, "FormlistSetDatacol3")))
        col4 = wait.until(EC.presence_of_element_located((By.ID, "FormlistSetDatacol4")))

        assert col1.is_selected() == False, "Checkbox must not be checked"
        assert col2.get_attribute("value") == 'row15-2', "Value must be row15-2"
        assert Select(col3).first_selected_option.get_attribute('value') == '10', "Selected value must be 10"
        assert col4.get_attribute("value") == 'row15-4', "Value must be row15-4"

    def test_example14_open_close_container(self, config):
        """Test example14: open/close container"""
        d, w = config["driver"], config["timeout"]
        get_url = '{}?appid=example14'.format(config["base_url"])

        logger.info('testing example14 at url: {}'.format(get_url))
        d.get(get_url)

        wait = WebDriverWait(d, w)
        elem = wait.until(EC.presence_of_element_located((By.TAG_NAME, "body")))

        oc1 = wait.until(EC.presence_of_element_located((By.ID, "OpenCloseElement1OpenCloseButton")))
        oc2 = wait.until(EC.presence_of_element_located((By.ID, "OpenCloseElement2OpenCloseButton")))
        oc3 = wait.until(EC.presence_of_element_located((By.ID, "OpenCloseElement3OpenCloseButton")))

        t1 = wait.until(EC.presence_of_element_located((By.ID, "OpenCloseElement1Content_SQLText1")))
        t2 = wait.until(EC.presence_of_element_located((By.ID, "OpenCloseElement1Content_SQLText2")))
        t3 = wait.until(EC.presence_of_element_located((By.ID, "OpenCloseElement2Content_SQLText3")))
        t4 = wait.until(EC.presence_of_element_located((By.ID, "OpenCloseElement2Content_SQLText4")))
        t5 = wait.until(EC.presence_of_element_located((By.ID, "OpenCloseElement3Content_SQLText5")))
        t6 = wait.until(EC.presence_of_element_located((By.ID, "OpenCloseElement3Content_SQLText6")))

        oc2.click()

        assert t3.is_displayed() == False, "Text3 must be hidden"
        assert t4.is_displayed() == False, "Text4 must be hidden"
        assert t5.is_displayed() == False, "Text5 must be hidden"
        assert t6.is_displayed() == False, "Text6 must be hidden"

        oc2.click()

        assert t3.is_displayed(), "Text3 must be displayed"
        assert t4.is_displayed(), "Text4 must be displayed"
        assert t5.is_displayed(), "Text5 must be displayed"
        assert t6.is_displayed(), "Text6 must be displayed"

        oc3.click()

        assert t5.is_displayed() == False, "Text5 must be hidden"
        assert t6.is_displayed() == False, "Text6 must be hidden"

        oc3.click()

        assert t5.is_displayed(), "Text5 must be displayed"
        assert t6.is_displayed(), "Text6 must be displayed"

        oc1.click()

        assert t1.is_displayed() == False, "Text1 must be hidden"
        assert t2.is_displayed() == False, "Text2 must be hidden"

        oc1.click()

        assert t1.is_displayed(), "Text1 must be displayed"
        assert t2.is_displayed(), "Text2 must be displayed"

        # Quit driver after test run has been finished
        d.quit()
