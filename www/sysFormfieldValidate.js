//-------1---------2---------3---------4---------5---------6---------7--------//
//- Copyright WEB/codeX, clickIT 2011 - 2026                                 -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//-                                                                          -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//- SYSTEM "FormFieldValidate"                                               -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//- FormFieldValidate                                                        -//
//-                                                                          -//
//-                                                                          -//
//-------1---------2---------3---------4---------5---------6---------7--------//


//------------------------------------------------------------------------------
//- CONSTRUCTOR "sysFormFieldValidate"
//------------------------------------------------------------------------------

function sysFormFieldValidate()
{
    //- validate regex
    this.ValidateRegex =
    {
        'DefaultString':              '^[a-zA-ZäöüÄÖÜß0-9 \\"\\/\\.\\-\\+:;,=<>_#&\\$\\!\\?\\(\\)]+$',
        'DefaultAtoZ':                '^[a-zA-Z]+$',
        'DefaultInteger':             '^[1-9][0-9]*$',
        'DefaultAtoZPlusNumbers':     '^[a-zA-Z0-9]+$',
        'DefaultAtoZUpper':           '^[A-Z]+$',
        'ZipCodeGerman':              '^[1-9][0-9][0-9][0-9][0-9]$',
        'UserName':                   '^[a-zA-Z0-9\\_]+$',
        'UserPass':                   '^[a-zA-Z0-9,!\\?\\_#]+$',
        'UserGroup':                  '^[a-zA-Z0-9\\_]+$',
        'MailAddress':                '^[a-zA-Z0-9\\-\\.\\_]+\\@[a-zA-Z0-9\\-\\.]+$',
        'PhoneNrInternational':       '^\\+[1-9][0-9]? ?\\([1-9][0-9]{1,6}\\) ?[0-9]{4,12}$',
        'PhoneNrGerman':              '^0[1-9][0-9]{1,6} ?[0-9]{4,12}$',
        'PhoneNrAreaGerman':          '^0[1-9][0-9]{1,6}$',
        'PhoneNrCountryCode':         '^\\+[0-9][0-9]$',
        'Country':                    '^(AF|AL|DZ|AS|AD|AO|AI|AQ|AG|AR|AM|AW|AU|AT|AZ|BS|BH|BD|BB|BY|BE|BZ|BJ|BM|BT|BO|BA|BW|BR|IO|VG|BN|BG|BF|BI|KH|CM|CA|CV|KY|CF|TD|CL|CN|CX|CC|CO|KM|CK|CR|HR|CU|CW|CY|CZ|CD|DK|DJ|DM|DO|TL|EC|EG|SV|GQ|ER|EE|ET|FK|FO|FJ|FI|FR|PF|GA|GM|GE|DE|GH|GI|GR|GL|GD|GU|GT|GG|GN|GW|GY|HT|HN|HK|HU|IS|IN|ID|IR|IQ|IE|IM|IL|IT|CI|JM|JP|JE|JO|KZ|KE|KI|XK|KW|KG|LA|LV|LB|LS|LR|LY|LI|LT|LU|MO|MK|MG|MW|MY|MV|ML|MT|MH|MR|MU|YT|MX|FM|MD|MC|MN|ME|MS|MA|MZ|MM|NA|NR|NP|NL|AN|NC|NZ|NI|NE|NG|NU|KP|MP|NO|OM|PK|PW|PS|PA|PG|PY|PE|PH|PN|PL|PT|PR|QA|CG|RE|RO|RU|RW|BL|SH|KN|LC|MF|PM|VC|WS|SM|ST|SA|SN|RS|SC|SL|SG|SX|SK|SI|SB|SO|ZA|KR|SS|ES|LK|SD|SR|SJ|SZ|SE|CH|SY|TW|TJ|TZ|TH|TG|TK|TO|TT|TN|TR|TM|TC|TV|VI|UG|UA|AE|GB|US|UY|UZ|VU|VA|VE|VN|WF|EH|YE|ZM|ZW)$',
        'StreetNr':                   '^[0-9]+ ?[abcdef]*$',
        'EuroWithCents':              '^[1-9][0-9]+,[0-9][0-9]$',
        'BarcodeZebra':               '^[0-9]{20,20}$',
        'NameGerman':                 '^[a-zA-ZäöüÄÖÜ\\.\\- ]+$',
        'NameUnitedStates':           '^[a-zA-Z\\.\\- ]+$'
    };

    //- validate regex aliases
    this.ValidateRegex['Quantity'] = this.ValidateRegex['DefaultInteger'];

    //- validate functions
    this.ValidateFunc =
    {
        'Float':                       this.Float,
        'MinMax':                      this.MinMax,
        'IPAddress':                   this.IPv4Address,
        'IPv4Address':                 this.IPv4Address,
        'IPv6Address':                 this.IPv6Address,
        'IPv4SubnetMask':              this.IPv4SubnetMask,
        'IPPort':                      this.IPPort,
        'DNSRecordName':               this.DNSRecordName,
        'DateInternational':           this.DateInternational,
        'DateGerman':                  this.DateGerman
    };
}


//------------------------------------------------------------------------------
//- METHOD "validate"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.validate = function()
{
    const ValidateID = this.FormObj.JSONConfig.Attributes.ValidateRef;
    const Value = this.FormObj.RuntimeGetDataFunc();
    console.debug('::validate FormObj:%s ValidateID:%s ValidateValue:%s', this.FormObj.ObjectID, ValidateID, Value);
    return this.validateByParams(ValidateID, Value, this.FormObj);
}


//------------------------------------------------------------------------------
//- METHOD "validateByParams"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.validateByParams = function(ValidateID, Value, FormObj)
{
    console.debug('::validate ValidateID:%s, Value:%s', ValidateID, Value);

    if (ValidateID === undefined) { return true; }

    const RegexString = this.ValidateRegex[ValidateID];

    if (RegexString !== undefined && Value !== undefined) {
        const Regex = new RegExp(RegexString, 'g');
        return (Value.search(Regex) == -1) ? true : false;
    }

    //- system validate
    try {
        if (Value !== undefined) {
            return this.ValidateFunc[ValidateID](Value, FormObj);
        }
    }
    catch(err) {
        console.debug('::validate err:%s', err);
    }

    //- user functons validate
    try {
        if (Value !== undefined) {
            return sysFactory.UserValidate.ValidateFunc[ValidateID](Value, FormObj);
        }
    }
    catch(err) {
        console.debug('::validate err:%s', err);
    }
}


//------------------------------------------------------------------------------
//- METHOD "MinMax"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.MinMax = function(Value, FormObj)
{
    const ErrorMsgMinValue = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.MIN_VALUE');
    const ErrorMsgMaxValue = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.MAX_VALUE');
    const ErrorMsgNotANumber = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.MINMAX_NAN');

    const CheckMinValue = FormObj.JSONConfig.Attributes.Min;
    const CheckMaxValue = FormObj.JSONConfig.Attributes.Max;

    console.debug('::validate checkMin:%s checkMax:%s Value:%s', CheckMinValue, CheckMaxValue, Value);

    if (isNaN(Value)) {
        return {
            "Error": true,
            "Message": ErrorMsgNotANumber
        };
    }

    if (Value < CheckMinValue) {
        return {
            "Error": true,
            "Message": ErrorMsgMinValue + CheckMinValue
        };
    }

    if (Value > CheckMaxValue) {
        return {
            "Error": true,
            "Message": ErrorMsgMaxValue + CheckMaxValue
        };
    }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "IPv4Address"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.IPv4Address = function(Value)
{
    const ErrorMsgOctetCount = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.IPv4ADDRESS_OCTET');
    const ErrorMsgInteger = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.IPv4ADDRESS_INTEGER');

    const IPArray = Value.split('.');

    console.debug('::validate IPv4Address IPArray:%o Length:%s', IPArray, IPArray.length);

    //- check correct octet count
    if (IPArray.length != 4) {
        return {
            "Error": true,
            "Message": ErrorMsgOctetCount
        };
    }

    for (const IPOctet of IPArray) {
        const checkNumber = parseInt(IPOctet);
        console.debug('::validate IPv4Address checkNumber:%s', checkNumber);
        if (isNaN(checkNumber) || checkNumber < 1 || checkNumber > 255) {
            return {
                "Error": true,
                "Message": ErrorMsgInteger
            };
        }
    }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "IPv4SubnetMask"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.IPv4SubnetMask = function(Value)
{
    const ErrorMsgOctetCount = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.IPv4SUBNET_OCTET');
    const ErrorMsgBitmask = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.IPv4SUBNET_BITMASK');

    const NetmaskArray = Value.split('.');

    //- check correct octet count
    if (NetmaskArray.length != 4) {
        return {
            "Error": true,
            "Message": ErrorMsgOctetCount
        };
    }

    const Octet1 = parseInt(NetmaskArray[0]);
    const Octet2 = parseInt(NetmaskArray[1]);
    const Octet3 = parseInt(NetmaskArray[2]);
    const Octet4 = parseInt(NetmaskArray[3]);

    if (Octet1 == 0 &&
        Octet2 == 0 &&
        Octet3 == 0 &&
        Octet4 == 0
    ) { return false; }

    if (Octet1 == 255 &&
        Octet2 == 255 &&
        Octet3 == 255 &&
        Octet4 == 255
    ) { return false; }

    const ValidValues = [ 0, 128, 192, 224, 240, 248, 252, 254 ];

    if (Octet1 > 0 && Octet1 < 255) {
        if (
            ValidValues.includes(Octet1) &&
            Octet2 == 0 &&
            Octet3 == 0 &&
            Octet4 == 0
        ) { return false; }
    }

    if (Octet1 == 255 && Octet2 < 255) {
        if (
            ValidValues.includes(Octet2) &&
            Octet3 == 0 &&
            Octet4 == 0
        ) { return false; }
    }

    if (Octet1 == 255 && Octet2 == 255 && Octet3 < 255) {
        if (
            ValidValues.includes(Octet3) &&
            Octet4 == 0
        ) { return false; }
    }

    if (Octet1 == 255 && Octet2 == 255 && Octet3 == 255 && Octet4 < 255) {
        if (
            ValidValues.includes(Octet4)
        ) { return false; }
    }

    return {
        "Error": true,
        "Message": ErrorMsgBitmask
    };
}


//------------------------------------------------------------------------------
//- METHOD "IPPort"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.IPPort = function(Value)
{
    const ErrorMsgPortEmpty = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.IP_PORT_EMPTY');
    const ErrorMsgPortRange = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.IP_PORT_RANGE');

    //- check empty string
    if (Value.length == 0) {
        return {
            "Error": true,
            "Message": ErrorMsgPortEmpty
        };
    }

    //- cast/check numerical value
    var Port = parseInt(Value);
    if (Port < 1 || Port > 65535) {
        return {
            "Error": true,
            "Message": ErrorMsgPortRange
        };
    }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "IPv6Address"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.IPv6Address = function(Value)
{
    const ErrorMsgQuadNibbleCount = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.IPv6ADDRESS_QUADNIBBLE_COUNT');
    const ErrorMsgQuadNibble = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.IPv6ADDRESS_QUADNIBBLE_SYNTAX');

    const IPArray = Value.split(':');

    //- check correct octet count
    if (IPArray.length != 8) {
        return {
            "Error": true,
            "Message": ErrorMsgQuadNibbleCount
        };
    }

    const checkHex = [ '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f' ];

    for (const QuadNibble of IPArray) {
        const QuadNibbleChars = QuadNibble.split('');
        for (const Char of QuadNibbleChars) {
            if (!checkHex.includes(Char)) {
                return {
                    "Error": true,
                    "Message": ErrorMsgQuadNibble
                };
            }
        }
    }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "DNSRecordName"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.DNSRecordName = function(Value)
{
    const ErrorMsgDNSNameLength = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.DNSNAME_LENGTH');
    const ErrorMsgDNSName = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.DNSNAME');

    const RecordNameLength = Value.length;
    console.debug('::validate DNSRecordName length:%s', RecordNameLength);

    if (RecordNameLength == 0 || RecordNameLength > 32) {
        return {
            "Error": true,
            "Message": ErrorMsgDNSNameLength
        };
    }

    const Regex = new RegExp('^[a-z0-9\\.\\-]+$', 'g');
    if (Value.search(Regex) == -1) {
        return {
            "Error": true,
            "Message": ErrorMsgDNSName
        };
    }

    if (Value.startsWith('-') || Value.endsWith('-') || Value.startsWith('.') || Value.endsWith('.')) {
        return {
            "Error": true,
            "Message": ErrorMsgDNSName
        };
    }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "DateInternational"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.DateInternational = function(Value)
{
    const ErrorMsgDateInternational = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.DATE_INTERNATIONAL_FORMAT');
    const ErrorMsgDateInternationalInvalid = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.DATE_GLOBAL_INVALIDDATE');

    const DateSplit = Value.split('-');

    const DateYear = DateSplit[0];
    const DateMonth = DateSplit[1];
    const DateDay = DateSplit[2];

    DateString = DateYear + '-' + DateMonth + '-' + DateDay;

    const DateObj = new Date(DateString);

    const CheckYear = DateObj.getFullYear();
    const CheckMonth = DateObj.getMonth();
    const CheckDay = DateObj.getDate();

    const DateValid = Date.parse(DateString);

    console.debug('CheckDate Year:%s Month:%s Day:%s CheckYear:%s CheckMonth:%s CheckDay:%s', DateYear, DateMonth, DateDay, CheckYear, CheckMonth, CheckDay);

    if (parseInt(DateYear) != CheckYear || parseInt(DateMonth) != CheckMonth+1 || parseInt(DateDay) != CheckDay) {
        return {
            "Error": true,
            "Message": ErrorMsgDateInternationalInvalid
        };
    }

    if (isNaN(DateValid) || DateYear.length != 4 || DateMonth.length != 2 || DateDay.length != 2) {
        return {
            "Error": true,
            "Message": ErrorMsgDateInternational
        };
    }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "DateGerman"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.DateGerman = function(Value)
{
    const ErrorMsgDateGerman = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.DATE_GERMAN_FORMAT');
    const ErrorMsgDateGermanInvalid = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.DATE_GLOBAL_INVALIDDATE');

    const DateSplit = Value.split('.');

    const DateYear = DateSplit[2];
    const DateMonth = DateSplit[1];
    const DateDay = DateSplit[0];

    DateString = DateYear + '-' + DateMonth + '-' + DateDay;

    const DateObj = new Date(DateString);

    const CheckYear = DateObj.getFullYear();
    const CheckMonth = DateObj.getMonth();
    const CheckDay = DateObj.getDate();

    const DateValid = Date.parse(DateString);

    console.debug('CheckDate Year:%s Month:%s Day:%s CheckYear:%s CheckMonth:%s CheckDay:%s', DateYear, DateMonth, DateDay, CheckYear, CheckMonth, CheckDay);

    if (parseInt(DateYear) != CheckYear || parseInt(DateMonth) != CheckMonth+1 || parseInt(DateDay) != CheckDay) {
        return {
            "Error": true,
            "Message": ErrorMsgDateGermanInvalid
        };
    }

    if (isNaN(DateObj) || DateYear.length != 4 || DateMonth.length != 2 || DateDay.length != 2) {
        return {
            "Error": true,
            "Message": ErrorMsgDateGerman
        };
    }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "Float"
//------------------------------------------------------------------------------

sysFormFieldValidate.prototype.Float = function(Value)
{
    const ErrorMsgFloatFormat = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.FLOAT_FORMAT_INCORRECT');

    console.debug('CheckFloat Value:%s', Value);

    if (Value.includes(',') || isNaN(parseFloat(Value)) )  {
        return {
            "Error": true,
            "Message": ErrorMsgFloatFormat
        };
    }

    return false;
}


//------------------------------------------------------------------------------
//- CONSTRUCTOR "sysFormFieldValidate"
//------------------------------------------------------------------------------

function sysFormFieldValidateGroup()
{
    this.ValidateFunc =
    {
        'CheckDiffer':               this.CheckDiffer,
        'CheckNull':                 this.CheckNull,
        'CheckEmpty':                this.CheckEmpty,
        'CheckDatePeriodOneYear':    this.CheckDatePeriodOneYear,
        'CheckDatePeriodOneYearDP':  this.CheckDatePeriodOneYearDP,
        'CheckItemsOr':              this.CheckItemsOr,
        'CheckItemsMatch':           this.CheckItemsMatch,
        'CheckTableRows':            this.CheckTableRows,
        'MinOneItemNotNull':         this.MinOneItemNotNull,
        'DNSRecordValuePlusType':    this.DNSRecordValuePlusType
    }
}


//------------------------------------------------------------------------------
//- METHOD "validate"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.validate = function(FunctionID, FormfieldItems)
{
    console.debug('::validateGroup FunctionID:%s FormfieldItems:%o', FunctionID, FormfieldItems);
    try {
        //- reset form style to validated
        for (const FormItem of FormfieldItems) {
            console.debug('::validateGroup FormItem:%o', FormItem);
            FormItem.setValidateStyle(false);
        }

        try {
            let RetValue = this.ValidateFunc[FunctionID](FormfieldItems);
            console.debug('::validateGroup RetValue:%o', RetValue);
            if (
                (typeof RetValue == 'object' && RetValue['Error'] == true) || (RetValue == true)) {
                for (const FormItem of FormfieldItems) {
                    FormItem.setValidateStyle(true);
                }
            }
            return RetValue;
        }
        catch(err) {
            console.debug('::validateGroup err:%s', err);
        }

        try {
            let RetValue = sysFactory.UserValidateGroup.ValidateFunc[FunctionID](FormfieldItems);
            console.debug('::validateGroup RetValue:%o', RetValue);
            if (
                (typeof RetValue == 'object' && RetValue['Error'] == true) || (RetValue == true)) {
                for (const FormItem of FormfieldItems) {
                    FormItem.setValidateStyle(true);
                }
            }
            return RetValue;
        }
        catch(err) {
            console.debug('::validateGroup err:%s', err);
        }
    }
    catch(err) {
        console.debug('::validateGroup err:%s', err);
        return false;
    }
}


//------------------------------------------------------------------------------
//- METHOD "CheckDiffer"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.CheckDiffer = function(Items)
{
    console.debug('FormValidate GroupDiffer Items:%o', Items);

    var UniqueElements = new Object();

    for (ItemID in Items) {
        Item = Items[ItemID];
        UniqueElements[Item.RuntimeGetDataFunc()] = 0;
    }

    for (ItemID in Items) {
        Item = Items[ItemID];
        UniqueElements[Item.RuntimeGetDataFunc()] += 1;
    }

    var FormFieldsCount = Object.keys(Items).length;
    var UniqueCount = Object.keys(UniqueElements).length;

    console.debug('FormValidate UniqueElements:%o FormCount:%s UniqueCount:%s', UniqueElements, FormFieldsCount, UniqueCount);

    return (UniqueCount == FormFieldsCount ? false : true);
}


//------------------------------------------------------------------------------
//- METHOD "CheckNull"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.CheckNull = function(Items)
{
    var i=0;
    for (Index in Items) {
        var Item = Items[Index];
        var ItemData = Item.RuntimeGetDataFunc();
        console.debug('::CheckNull Item:%o ItemData:%s', Item, ItemData);
        if (ItemData == '<NULL>') { return true; }
    }
    return false;
}


//------------------------------------------------------------------------------
//- METHOD "CheckEmpty"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.CheckEmpty = function(Items)
{
    var i=0;
    for (Index in Items) {
        var Item = Items[Index];
        var ItemData = Item.RuntimeGetDataFunc();
        console.debug('::CheckEmpty Item:%o ItemData:%s', Item, ItemData);
        if (ItemData.length == 0) { return true; }
    }
    return false;
}


//------------------------------------------------------------------------------
//- METHOD "CheckDatePeriodOneYear"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.CheckDatePeriodOneYear = function(Items)
{
    try {
        const ItemStartDay = Items[0];
        const ItemStartMonth = Items[1];
        const ItemStartYear = Items[2];

        const ItemEndDay = Items[3];
        const ItemEndMonth = Items[4];
        const ItemEndYear = Items[5];

        var BeginDay = ItemStartDay.RuntimeGetDataFunc();
        var BeginMonth = ItemStartMonth.RuntimeGetDataFunc();
        var BeginYear = ItemStartYear.RuntimeGetDataFunc();

        var EndDay = ItemEndDay.RuntimeGetDataFunc();
        var EndMonth = ItemEndMonth.RuntimeGetDataFunc();
        var EndYear = ItemEndYear.RuntimeGetDataFunc();

        if (BeginDay === undefined || EndDay === undefined) { return true; }

        var DateBeginn = new Date(BeginMonth+"/"+BeginDay+"/"+BeginYear);
        var DateEnd = new Date(EndMonth+"/"+EndDay+"/"+EndYear);

        var PeriodTime = DateEnd.getTime()-DateBeginn.getTime();
        var PeriodDays = PeriodTime / (1000*3600*24);
    }
    catch(err) {
        PeriodDays = 1000;
        console.debug('::CheckDatePeriodOneYear err:%s', err);
    }
    console.debug('::validate grouped CheckDatePeriodOneYear BT:%s BM:%s MJ:%s ET:%s EM:%s EJ:%s DateBeginn:%s DateEnd:%s Period:%s', BeginDay, BeginMonth, BeginYear, EndDay, EndMonth, EndYear, DateBeginn, DateEnd, PeriodDays);
    return (PeriodDays > 365 ? true : false);
}


//------------------------------------------------------------------------------
//- METHOD "CheckDatePeriodOneYearDP"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.CheckDatePeriodOneYearDP = function(Items)
{
    try {
        const DateStartSplit = Items[0].RuntimeGetDataFunc().split('-');
        const DateEndSplit = Items[1].RuntimeGetDataFunc().split('-');

        var BeginDay = DateStartSplit[2];
        var BeginMonth = DateStartSplit[1];
        var BeginYear = DateStartSplit[0];

        var EndDay = DateEndSplit[2];
        var EndMonth = DateEndSplit[1];
        var EndYear = DateEndSplit[0];

        if (BeginDay === undefined || EndDay === undefined) { return true; }

        var DateBeginn = new Date(BeginMonth+"/"+BeginDay+"/"+BeginYear);
        var DateEnd = new Date(EndMonth+"/"+EndDay+"/"+EndYear);

        var PeriodTime = DateEnd.getTime()-DateBeginn.getTime();
        var PeriodDays = PeriodTime / (1000*3600*24);
    }
    catch(err) {
        PeriodDays = 1000;
        console.debug('::CheckDatePeriodOneYear err:%s', err);
    }
    console.debug('::validate grouped CheckDatePeriodOneYear BT:%s BM:%s MJ:%s ET:%s EM:%s EJ:%s DateBeginn:%s DateEnd:%s Period:%s', BeginDay, BeginMonth, BeginYear, EndDay, EndMonth, EndYear, DateBeginn, DateEnd, PeriodDays);
    return (PeriodDays > 365 ? true : false);
}


//------------------------------------------------------------------------------
//- METHOD "CheckItemsOr"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.CheckItemsOr = function(Items)
{
    const ErrorMessage = sysFactory.getText('TXT.SYS.ERROR.FORMVALIDATE.FIELDS_2ITEMS_OR_LENGTH');

    const Item1Value = Items[0].RuntimeGetDataFunc();
    const Item2Value = Items[1].RuntimeGetDataFunc();

    console.debug('Val1:%s Val2:%s', Item1Value.length, Item2Value.length);

    if (Item1Value.length == 0 && Item2Value.length == 0) {
        return {
            "Error": true,
            "Message": ErrorMessage
        };
    }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "CheckItemsMatch"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.CheckItemsMatch = function(Items)
{
    const Attributes1 = Items[0].JSONConfig.Attributes;
    const Attributes2 = Items[1].JSONConfig.Attributes;

    const Item1Value = Items[0].RuntimeGetDataFunc();
    const Item2Value = Items[1].RuntimeGetDataFunc();

    console.debug('Val1:%s Val2:%s', Item1Value.length, Item2Value.length);

    if (Item1Value != Item2Value) {
        return true;
    }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "MinOneItemNotNull"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.MinOneItemNotNull = function(Items)
{
    var ItemsNotNull = 0;

    for (Index in Items) {
        Item = Items[Index];
        const ItemValue = Items[Index].RuntimeGetDataFunc();
        if (ItemValue.length > 0) {
            ItemsNotNull += 1;
        }
    }

    if (ItemsNotNull == 0) { return true; }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "CheckTableRows"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.CheckTableRows = function(Items)
{
    const TableData = Items[0].RuntimeGetDataFunc();

    if (TableData.length == 0) {
        return true;
    }

    return false;
}


//------------------------------------------------------------------------------
//- METHOD "DNSRecordValuePlusType"
//------------------------------------------------------------------------------

sysFormFieldValidateGroup.prototype.DNSRecordValuePlusType = function(Items)
{
    const DNSValueTypeObj = Items[0];
    const DNSValueObj = Items[1];

    const DNSValueType = DNSValueTypeObj.RuntimeGetDataFunc();
    const DNSValue = DNSValueObj.RuntimeGetDataFunc();

    var ValidateID;

    if (DNSValueType == 'A') { ValidateID = 'IPv4Address'; }
    if (DNSValueType == 'AAAA') { ValidateID = 'IPv6Address'; }
    if (DNSValueType == 'CNAME') { ValidateID = 'DNSRecordName'; }
    if (DNSValueType == 'MX') { ValidateID = 'DNSRecordName'; }
    if (DNSValueType == 'TXT') { return false; }
    if (DNSValueType == 'SRV') { return false; }

    console.debug('::validateGroup ValidateID:%o ValidateValue:', ValidateID, DNSValue);

    return DNSValueObj.ValidateObj.validateByParams(ValidateID, DNSValue);
}
