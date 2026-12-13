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

    get_url = 'http://x0-app.x0.localnet/python/Index.py?appid=test_formfield_validation'

    logger.info('test (get) url:{}'.format(get_url))

    confparams["driver"].get(get_url)

    return confparams


def check_formfield_data(d, w, formid, keys, submit, css_class):

    # Check the validity using the "css_class" parameter. Use
    # "border-success" to check for validity, or "border-danger" to check for invalidity.

    time.sleep(0.1)

    input_el = WebDriverWait(d, w).until(EC.presence_of_element_located(
        (By.ID, 'FormFieldValidationList{}'.format(formid))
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


class TestFormFieldValidation:

    def test_default_string_negative(self, config):
        """Check validation type DefaultString invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultString",
            "\\hello __:{}",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultString",
            "%% not allowed",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultString",
            "Also § not allowed",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_default_string(self, config):
        """Check validation type DefaultString"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultString",
            "Vong 1 Ödipuskomplex maßlos gequält, übt Wilfried zyklisches Jodeln. äöüÄÖÜß +:;,=<>_#&!?",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultString",
            "Hello this is a test-string!",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_default_atoz_negative(self, config):
        """Check validation type DefaultAtoZ failing"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultAtoZ",
            "1234abcDF",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_default_atoz(self, config):
        """Check validation type DefaultAtoZ"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultAtoZ",
            "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_default_integer_nullable(self, config):
        """Check validation type DefaultInteger nullable"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultInteger",
            "",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_default_integer_negative(self, config):
        """Check validation type DefaultInteger failing"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultInteger",
            "aaaa1234567890",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultInteger",
            "-1",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultInteger",
            "0.1",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultInteger",
            "0,1",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_default_integer(self, config):
        """Check validation type DefaultInteger"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultInteger",
            "1234567890",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultInteger",
            "1",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultInteger",
            "123238768732648726387263876328746",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_default_atozplusnumbers_negative(self, config):
        """Check validation type AtoZPlusNumbers failing"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultAtoZPlusNumbers",
            "rstuvwxyz-RSTUVWXYZ0123456789!!!",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_default_atozplusnumbers(self, config):
        """Check validation type AtoZPlusNumbers"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultAtoZPlusNumbers",
            "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_default_atozupper_negative(self, config):
        """Check validation type DefaultAtoZUpper failing"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultAtoZUpper",
            "abcABC123",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_default_atozupper(self, config):
        """Check validation type DefaultAtoZUpper"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultAtoZUpper",
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_default_dateinternational_negative(self, config):
        """Check validation type DefaultDateInternational failing"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "abc",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "2021-13-24",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "2021-11-32",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "2021-11-31",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "2021-1-24",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "2021-2-1",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "21-12-24",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "2022-12-2",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_default_dateinternational(self, config):
        """Check validation type DefaultDateInternational"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "2021-12-24",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "2000-01-01",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "1988-07-08",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "1974-04-08",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateInternational",
            "2050-11-12",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_default_date_negative(self, config):
        """Check validation type DefaultDate failing"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateGerman",
            "24.13.2021",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateGerman",
            "31.11.2021",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateGerman",
            "32.04.2021",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateGerman",
            "07.24.1981",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_default_date(self, config):
        """Check validation type DefaultDate"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateGerman",
            "24.12.2021",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateGerman",
            "01.01.1973",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateGerman",
            "20.10.2098",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDateGerman",
            "03.03.1845",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_datepicker(self, config):
        """Check Datepicker International Date picker"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldDefaultDatepicker",
            "08/03/2022",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_zipcode_negative(self, config):
        """Check validation type ZipCode failing"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "1021",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "01235",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "00000",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "000000",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "010000",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "00000",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "01000",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_zipcode(self, config):
        """Check validation type ZipCodeGerman"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "10245",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "67316",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "37135",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldZipCodeGerman",
            "58731",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_username_negative(self, config):
        """Check validation type UserName invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldUserName",
            "John Baßler 1984",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_username(self, config):
        """Check validation type UserName"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldUserName",
            "John_Doe_1984",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_userpass(self, config):
        """Check validation type UserPass"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldUserPass",
            "G5a_I#f#5TCkA!rF?8R3a",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_usergroup(self, config):
        """Check validation type UserGroup"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldUserGroup",
            "User_Group23",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_mailaddress_negative(self, config):
        """Check validation type MailAddress invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldMailAddress",
            "j.schaumschläger@@domain.com",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldMailAddress",
            "address@domain_test.de",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldMailAddress",
            "address:test@domaintest.org",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_mailaddress(self, config):
        """Check validation type MailAddress"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldMailAddress",
            "j.von_boesboerger-schaumschlaeger@click-it.online",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_phonenrinternational_negative(self, config):
        """Check validation type PhoneNrInternational invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+49 35 91123456789",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+49 030 1233434",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+49 (030) 1233434",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+0 (20) 7863534",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+0(20)7863534",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+0(20) 7863534",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_phonenrinternational(self, config):
        """Check validation type PhoneNrInternational"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+49 (3012) 123456789",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+49(30)123456789",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+1 (123) 123456789",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+44 (734) 123456789",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+44(734)123456789",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+44 (734)123456789",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+61 (123) 123456789",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrInternational",
            "+39 (22) 123456789",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_phonenr_german_negative(self, config):
        """Check validation type PhoneNr invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrGerman",
            "359 1123456789",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrGerman",
            "2131123456789",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrGerman",
            "2131123456789",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_phonenr_german(self, config):
        """Check validation type PhoneNr"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrGerman",
            "0359 1123456789",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrGerman",
            "06356 6163",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrGerman",
            "063566163",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrGerman",
            "030 763454",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrGerman",
            "030 91634565",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrGerman",
            "0721 6362772",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrGerman",
            "07216362772",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_phonenrarea_negative(self, config):
        """Check validation type PhoneNrArea invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrAreaGerman",
            "3591",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrAreaGerman",
            "759123",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrAreaGerman",
            "085129123",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrAreaGerman",
            "abc",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrAreaGerman",
            "abc",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_phonenrarea(self, config):
        """Check validation type PhoneNrArea"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrAreaGerman",
            "03591",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrAreaGerman",
            "0621",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldPhoneNrAreaGerman",
            "030",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_quantity_negative(self, config):
        """Check validation type Quantity invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldQuantity",
            "123 a",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldQuantity",
            "-1",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldQuantity",
            "073",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_quantity(self, config):
        """Check validation type Quantity"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldQuantity",
            "123",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldQuantity",
            "5734",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_country_negative(self, config):
        """Check validation type Country invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "XF",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "QK",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "LP",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_country(self, config):
        """Check validation type Country"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "DE",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "US",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "GB",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "GD",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "FO",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "TR",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "KR",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldCountry",
            "MX",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_streetnr_negative(self, config):
        """Check validation type StreetNr invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldStreetNr",
            "a123",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldStreetNr",
            "a123",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_streetnr(self, config):
        """Check validation type StreetNr"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldStreetNr",
            "123c",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldStreetNr",
            "57 a",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldStreetNr",
            "57a",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldStreetNr",
            "0",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldStreetNr",
            "1",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_eurowithcents_negative(self, config):
        """Check validation type EuroWithCents invalid"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldEuroWithCents",
            "000,23",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldEuroWithCents",
            "10,1",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldEuroWithCents",
            "-10",
            "FormFieldSubmitButton",
            "border-danger"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldEuroWithCents",
            "5",
            "FormFieldSubmitButton",
            "border-danger"
        )

    def test_eurowithcents(self, config):
        """Check validation type EuroWithCents"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldEuroWithCents",
            "9000,23",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldEuroWithCents",
            "20,57",
            "FormFieldSubmitButton",
            "border-success"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldEuroWithCents",
            "89,99",
            "FormFieldSubmitButton",
            "border-success"
        )

    def test_barcode(self, config):
        """Check validation type Barcode"""
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldBarcode",
            "00752514253625263622",
            "FormFieldSubmitButton",
            "form-control"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldBarcode",
            "45804117594746437939",
            "FormFieldSubmitButton",
            "form-control"
        )
        assert check_formfield_data(
            config["driver"], config["timeout"],
            "FormFieldBarcode",
            "145804117594746437939",
            "FormFieldSubmitButton",
            "border-danger"
        )
        config["driver"].quit()
