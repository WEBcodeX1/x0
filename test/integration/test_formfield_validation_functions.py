import os
import json
import time
import pytest
import logging

from selenium import webdriver
from selenium.webdriver.common.by import By
from selenium.webdriver.common.action_chains import ActionChains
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

    confparams = {}
    confparams["timeout"] = 3
    confparams["driver"] = wd

    get_url = 'http://x0-app.x0.localnet/python/Index.py?appid=test_formfield_validation2'

    logger.info('test (get) url:{}'.format(get_url))

    confparams["driver"].get(get_url)

    return confparams


def check_formfield_data(d, w, formid, keys, submit, css_class):

    # Check the validity using the "css_class" parameter. Use
    # "border-success" to check for validity, or "border-danger" to check for invalidity.

    time.sleep(0.1)

    input_el = WebDriverWait(d, w).until(EC.presence_of_element_located(
        (By.ID, 'FormValidationList1{}'.format(formid))
    ))

    input_el.clear()
    input_el.send_keys(keys)

    submit_el = d.find_element(
        By.ID, submit
    )

    actions = ActionChains(d)
    actions.move_to_element(submit_el).perform()

    submit_el.click()

    if css_class in input_el.get_attribute("class").split():
        return True
    else:
        return False


class TestFormFieldValidationFunctions:

    def test_function_float_negative(self, config):
        """Check validation type Float invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueFloat",
            "a",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueFloat",
            "1,2",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueFloat",
            "-1,5",
            "FormFieldSubmitButton1",
            "border-danger"
        )

    def test_function_float(self, config):
        """Check validation type Float"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueFloat",
            "1",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueFloat",
            "1.2",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueFloat",
            "-1.5",
            "FormFieldSubmitButton1",
            "border-success"
        )

    def test_function_min_max_negative(self, config):
        """Check validation min/max invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueMinMax",
            "1",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueMinMax",
            "-2",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueMinMax",
            "a",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueMinMax",
            "9",
            "FormFieldSubmitButton1",
            "border-danger"
        )

    def test_function_min_max(self, config):
        """Check validation min/max"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueMinMax",
            "10",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueMinMax",
            "12",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueMinMax",
            "15",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldValueMinMax",
            "20",
            "FormFieldSubmitButton1",
            "border-success"
        )

    def test_function_ipv4_address_negative(self, config):
        """Check validation type IPv4 address invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Address",
            "0.2.3.4",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Address",
            "24.4.8.",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Address",
            "256.1.7.32",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Address",
            ".23.7.125",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Address",
            "34.734.23.834",
            "FormFieldSubmitButton1",
            "border-danger"
        )

    def test_function_ipv4_address(self, config):
        """Check validation type IPv4 address"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Address",
            "10.27.34.3",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Address",
            "227.234.234.145",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Address",
            "14.22.8.1",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Address",
            "20.1.25.125",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Address",
            "245.245.245.245",
            "FormFieldSubmitButton1",
            "border-success"
        )

    def test_function_ipv6_address_negative(self, config):
        """Check validation type IPv6 address invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            "1.2.3.4",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            "a000:b000:c000:c000:c000:c000:c000:c000:",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            "a0002:b000:c000:c000:c000:c000:c000:c000:",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            ":a000:b000:c000:c000:c000:c000:c000:c000",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            "a000:b000:g000:c000:c000:c000:c000:c000",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            "a000b000c000c000c000c000c000c000",
            "FormFieldSubmitButton1",
            "border-danger"
        )

    def test_function_ipv6_address(self, config):
        """Check validation type IPv6 address"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            "a27d:0000:0000:2034:0000:0000:34a4:20af",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            "2750:27ae:1020:1000:2af6:0000:34a4:20af",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            "7a4f:2030:00ba:7fe2:f020:0000:2030:20af",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            "1000:2000:3000:afe2:3e42:0000:34a4:20af",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv6Address",
            "7afe:a300:be23:afe2:3e42:0000:34a4:20af",
            "FormFieldSubmitButton1",
            "border-success"
        )

    def test_function_ipv4_subnet_negative(self, config):
        """Check validation type IPv4 subnet invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Subnet",
            "1.2.3.4",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Subnet",
            "128.255.255.0",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Subnet",
            "255.128.255.192",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Subnet",
            "0.255.255.255",
            "FormFieldSubmitButton1",
            "border-danger"
        )

    def test_function_ipv4_subnet(self, config):
        """Check validation type IPv4 subnet"""

        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Subnet",
            "255.192.0.0",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Subnet",
            "192.0.0.0",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Subnet",
            "0.0.0.0",
            "FormFieldSubmitButton1",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPv4Subnet",
            "255.255.255.255",
            "FormFieldSubmitButton1",
            "border-success"
        )

    def test_function_ipport_negative(self, config):
        """Check validation type IP port invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "-1",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "-12",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "0",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "65536",
            "FormFieldSubmitButton1",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "100000",
            "FormFieldSubmitButton1",
            "border-danger"
        )

    def test_function_ipport(self, config):
        """Check validation type IP port"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "1",
            "FormFieldSubmitButton1",
            "form-control"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "20",
            "FormFieldSubmitButton1",
            "form-control"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "200",
            "FormFieldSubmitButton1",
            "form-control"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "1200",
            "FormFieldSubmitButton1",
            "form-control"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "22345",
            "FormFieldSubmitButton1",
            "form-control"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldIPPort",
            "65535",
            "FormFieldSubmitButton1",
            "form-control"
        )

    def test_function_dns_record_negative(self, config):
        """Check invalid DNS record type input combinations"""

        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)

        dnsrec_type = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList1FormFieldDNSRecordType")))
        dnsrec_value = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList1FormFieldDNSRecordValue")))
        btn_submit = wait.until(EC.presence_of_element_located((By.ID, "FormFieldSubmitButton1")))

        dnsrec_type.clear()
        dnsrec_type.send_keys('A')
        dnsrec_value.send_keys('1.2.3.')
        btn_submit.click()

        assert 'border-danger' in dnsrec_value.get_attribute("class").split(), "Wrong CSS set on element"

        dnsrec_type.clear()
        dnsrec_type.send_keys('A')
        dnsrec_value.clear()
        dnsrec_value.send_keys('300.20.81.45')
        btn_submit.click()

        assert 'border-danger' in dnsrec_value.get_attribute("class"), "Wrong CSS set on element"

        dnsrec_type.clear()
        dnsrec_type.send_keys('A')
        dnsrec_value.clear()
        dnsrec_value.send_keys('300.20.81.45')
        btn_submit.click()

        assert 'border-danger' in dnsrec_value.get_attribute("class"), "Wrong CSS set on element"

        dnsrec_type.clear()
        dnsrec_type.send_keys('AAAA')
        dnsrec_value.clear()
        dnsrec_value.send_keys('a472.x0.30.40.50.bc.30.c0')
        btn_submit.click()

        assert 'border-danger' in dnsrec_value.get_attribute("class"), "Wrong CSS set on element"

        dnsrec_type.clear()
        dnsrec_type.send_keys('AAAA')
        dnsrec_value.clear()
        dnsrec_value.send_keys('a472.20.30.40.50.bc.30')
        btn_submit.click()

        assert 'border-danger' in dnsrec_value.get_attribute("class"), "Wrong CSS set on element"

        dnsrec_type.clear()
        dnsrec_type.send_keys('CNAME')
        dnsrec_value.clear()
        dnsrec_value.send_keys('a/b')
        btn_submit.click()

        assert 'border-danger' in dnsrec_value.get_attribute("class"), "Wrong CSS set on element"

        dnsrec_type.clear()
        dnsrec_type.send_keys('CNAME')
        dnsrec_value.clear()
        dnsrec_value.send_keys('ab(b)')
        btn_submit.click()

        assert 'border-danger' in dnsrec_value.get_attribute("class"), "Wrong CSS set on element"

    def test_function_dns_record(self, config):
        """Check valid DNS record type input combinations"""

        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)

        dnsrec_type = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList1FormFieldDNSRecordType")))
        dnsrec_value = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList1FormFieldDNSRecordValue")))
        btn_submit = wait.until(EC.presence_of_element_located((By.ID, "FormFieldSubmitButton1")))

        dnsrec_type.clear()
        dnsrec_type.send_keys('A')
        dnsrec_value.clear()
        dnsrec_value.send_keys('1.2.3.4')
        btn_submit.click()

        assert 'form-control' in dnsrec_type.get_attribute("class"), "Wrong CSS set on element"

        dnsrec_type.clear()
        dnsrec_type.send_keys('A')
        dnsrec_value.clear()
        dnsrec_value.send_keys('84.37.126.83')
        btn_submit.click()

        assert 'form-control' in dnsrec_type.get_attribute("class"), "Wrong CSS set on element"

        dnsrec_type.clear()
        dnsrec_type.send_keys('AAAA')
        dnsrec_value.clear()
        dnsrec_value.send_keys('27f2:a2cb:0:0:32ae:5730:2aef:0')
        btn_submit.click()

        assert 'form-control' in dnsrec_type.get_attribute("class"), "Wrong CSS set on element"

        dnsrec_type.clear()
        dnsrec_type.send_keys('CNAME')
        dnsrec_value.clear()
        dnsrec_value.send_keys('www.test.de')
        btn_submit.click()

        assert 'form-control' in dnsrec_type.get_attribute("class"), "Wrong CSS set on element"

    def test_group_check_differ_negative(self, config):
        """Check validation type group checkdiffer invalid"""

        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)

        unique1 = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList2FormFieldUnique1")))
        unique2 = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList2FormFieldUnique2")))
        unique3 = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList2FormFieldUnique3")))
        btn_submit = wait.until(EC.presence_of_element_located((By.ID, "FormFieldSubmitButton2")))

        unique1.send_keys('a')
        unique2.send_keys('a')
        unique3.send_keys('a')
        btn_submit.click()

        assert 'border-danger' in unique1.get_attribute("class"), "Wrong CSS set on element"
        assert 'border-danger' in unique2.get_attribute("class"), "Wrong CSS set on element"
        assert 'border-danger' in unique3.get_attribute("class"), "Wrong CSS set on element"

        unique1.clear()
        unique1.send_keys('A')
        unique2.clear()
        unique2.send_keys('b')
        unique3.clear()
        unique3.send_keys('A')
        btn_submit.click()

        assert 'border-danger' in unique1.get_attribute("class"), "Wrong CSS set on element"
        assert 'border-danger' in unique2.get_attribute("class"), "Wrong CSS set on element"
        assert 'border-danger' in unique3.get_attribute("class"), "Wrong CSS set on element"

    def test_group_check_differ(self, config):
        """Check validation type group checkdiffer invalid"""

        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)

        unique1 = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList2FormFieldUnique1")))
        unique2 = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList2FormFieldUnique2")))
        unique3 = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList2FormFieldUnique3")))
        btn_submit = wait.until(EC.presence_of_element_located((By.ID, "FormFieldSubmitButton2")))

        unique1.send_keys('A')
        unique2.send_keys('b')
        unique3.send_keys('c')
        btn_submit.click()

        assert 'form-control' in unique1.get_attribute("class"), "Wrong CSS set on element"
        assert 'form-control' in unique2.get_attribute("class"), "Wrong CSS set on element"
        assert 'form-control' in unique3.get_attribute("class"), "Wrong CSS set on element"

        unique1.clear()
        unique1.send_keys('A')
        unique2.clear()
        unique2.send_keys('b')
        unique3.clear()
        unique3.send_keys('C')
        btn_submit.click()

        assert 'form-control' in unique1.get_attribute("class"), "Wrong CSS set on element"
        assert 'form-control' in unique2.get_attribute("class"), "Wrong CSS set on element"
        assert 'form-control' in unique3.get_attribute("class"), "Wrong CSS set on element"

    def test_group_check_date_period_outside_1year(self, config):
        """Check validation type group check date period 1year invalid nr1"""

        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)

        date_start = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList3FormFieldDateFrom")))
        date_end = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList3FormFieldDateTo")))
        btn_submit = wait.until(EC.presence_of_element_located((By.ID, "FormFieldSubmitButton3")))

        date_start.send_keys('01/01/2025')
        date_end.send_keys('02/01/2026/')
        btn_submit.click()

        assert 'border-danger' in date_start.get_attribute("class"), "Wrong CSS set on element"
        assert 'border-danger' in date_end.get_attribute("class"), "Wrong CSS set on element"

    def test_group_check_date_period_inside_1year1(self, config):
        """Check validation type group check date period 1year invalid"""

        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)

        date_start = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList3FormFieldDateFrom")))
        date_end = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList3FormFieldDateTo")))
        btn_submit = wait.until(EC.presence_of_element_located((By.ID, "FormFieldSubmitButton3")))

        date_start.send_keys('01/01/2025')
        date_end.send_keys('01/01/2026/')
        btn_submit.click()

        assert 'form-control' in date_start.get_attribute("class"), "Wrong CSS set on element"
        assert 'form-control' in date_end.get_attribute("class"), "Wrong CSS set on element"

    def test_group_check_date_period_inside_1year2(self, config):
        """Check validation type group check date period 1year nr1"""

        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)

        date_start = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList3FormFieldDateFrom")))
        date_end = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList3FormFieldDateTo")))
        btn_submit = wait.until(EC.presence_of_element_located((By.ID, "FormFieldSubmitButton3")))

        date_start.send_keys('01/01/2025')
        date_end.send_keys('02/01/2025')
        btn_submit.click()

        assert 'form-control' in date_start.get_attribute("class"), "Wrong CSS set on element"
        assert 'form-control' in date_end.get_attribute("class"), "Wrong CSS set on element"

    def test_group_check_date_period_wrong_date_input1(self, config):
        """Check validation type group check date period 1year nr2"""

        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)

        date_start = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList3FormFieldDateFrom")))
        date_end = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList3FormFieldDateTo")))
        btn_submit = wait.until(EC.presence_of_element_located((By.ID, "FormFieldSubmitButton3")))

        date_start.send_keys('2025/01/01')
        date_end.send_keys('2025/02/01')
        btn_submit.click()

        assert 'border-danger' in date_start.get_attribute("class") , "Wrong CSS set on element"
        assert 'border-danger' in date_end.get_attribute("class") , "Wrong CSS set on element"

    def test_group_check_date_period_wrong_date_input2(self, config):
        """Check validation type group check date period 1year nr3"""

        d, w = config["driver"], config["timeout"]
        wait = WebDriverWait(d, w)

        date_start = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList3FormFieldDateFrom")))
        date_end = wait.until(EC.presence_of_element_located((By.ID, "FormValidationList3FormFieldDateTo")))
        btn_submit = wait.until(EC.presence_of_element_located((By.ID, "FormFieldSubmitButton3")))

        date_start.send_keys('2024/02/01')
        date_end.send_keys('2024/07/20')
        btn_submit.click()

        assert 'border-danger' in date_start.get_attribute("class") , "Wrong CSS set on element"
        assert 'border-danger' in date_end.get_attribute("class") , "Wrong CSS set on element"

        config["driver"].quit()
