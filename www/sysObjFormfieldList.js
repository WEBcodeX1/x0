//-------1---------2---------3---------4---------5---------6---------7--------//
//- Copyright WEB/codeX, clickIT 2011 - 2026                                 -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//-                                                                          -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//- SYSTEM OBJECT "FormFieldList"                                            -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//-                                                                          -//
//-                                                                          -//
//-                                                                          -//
//-------1---------2---------3---------4---------5---------6---------7--------//


//------------------------------------------------------------------------------
//- CONSTRUCTOR "sysFormFieldList"
//------------------------------------------------------------------------------

function sysFormfieldList()
{
    this.ObjectType             = 'FormfieldList'                       //- System Object Type
    this.overrideDOMObjectID    = true;                                 //- Override recursive ObjectID

    this.FormfieldItems         = new Array();                          //- Formfield Object Array
    this.PostRequestData        = new sysRequestDataHandler();          //- Request Data Handler

    this.SetDataMechanism       = 'KeyValue'                            //- Set Data Key/Value Pair Type

    this.DOMType                = 'form';                               //- Enclosed Form Element

    this.ValidateGroupObj       = new sysFormFieldValidateGroup();      //- Validate Group Object

    this.EventListeners         = new Object();                         //- Event Listeners
    this.ChildObjects           = new Array();                          //- Child Objects
}

sysFormfieldList.prototype = new sysBaseObject();


//------------------------------------------------------------------------------
//- Inherit Class Methods
//------------------------------------------------------------------------------

sysFormfieldList.prototype.processSourceObjects = sysSourceObjectHandler.prototype.processSourceObjects;


//------------------------------------------------------------------------------
//- METHOD "init"
//------------------------------------------------------------------------------

sysFormfieldList.prototype.init = function()
{
    const Attributes = this.JSONConfig.Attributes;

    console.debug('::sysFormfieldList init() Attributes:%o', Attributes);

    if (Attributes.Style !== undefined) {
        this.DOMStyle = Attributes.Style;
    }

    for (const ObjectID of Attributes.ObjectIDs)
    {
        let JSONConfig = structuredClone(
            sysFactory.DataObject.XMLRPCResultData[ObjectID]
        );

        const InstanceObjectID = this.ObjectID + ObjectID;

        if (Attributes.Disable !== undefined) {
            JSONConfig.Attributes.Disabled = true;
        }

        this.FormfieldItems.push(
            this.setupFormObject(ObjectID, InstanceObjectID, JSONConfig)
        );
    }

    console.debug('::sysFormfieldList init() FormfieldItems:%o', this.FormfieldItems);

    let EventListenerObj = new Object();
    EventListenerObj['Type'] = 'mousedown';
    EventListenerObj['Element'] = this.EventListenerRightClick.bind(this);
    this.EventListeners['ContextMenuOpen'] = EventListenerObj;

    //- grid processing
    this.genGrid(Attributes);
}


//------------------------------------------------------------------------------
//- METHOD "setupFormObject"
//------------------------------------------------------------------------------

sysFormfieldList.prototype.setupFormObject = function(ObjectID, InstanceObjectID, JSONConfig)
{
    let FormObj = new sysFactory.SetupClasses[JSONConfig.Type]();
    FormObj.overrideDOMObjectID = true;
    FormObj.ObjectID = InstanceObjectID;
    FormObj.KeyID = (JSONConfig.Attributes.KeyID === undefined) ? ObjectID : JSONConfig.Attributes.KeyID;
    FormObj.JSONConfig = JSONConfig;
    FormObj.init();
    return FormObj;
}


//------------------------------------------------------------------------------
//- METHOD "EventListenerRightClick"
//------------------------------------------------------------------------------

sysFormfieldList.prototype.EventListenerRightClick = function(Event)
{
    let ContextMenuItems = this.JSONConfig.Attributes.ContextMenuItems;

    //- check for right click on mousedown
    if (Event.button == 2 && ContextMenuItems !== undefined)
    {
        let ContextMenu             = new sysContextMenu();

        ContextMenu.ID              = 'CtMenu_' + this.ObjectID;
        ContextMenu.ItemConfig      = ContextMenuItems;
        ContextMenu.ScreenObject    = this.ScreenObject;
        ContextMenu.ParentObject    = this;
        ContextMenu.pageX           = Event.pageX;
        ContextMenu.pageY           = Event.pageY;

        ContextMenu.init();
    }
}


//------------------------------------------------------------------------------
//- METHOD "genGrid"
//------------------------------------------------------------------------------

sysFormfieldList.prototype.genGrid = function(Attrributes)
{
    let GridGenerator = new sysGridGenerator(this.FormfieldItems);

    GridGenerator.init(
        Attrributes.RowStyle,
        Attrributes.ColStyle,
        Attrributes.RowAfterElements,
        Attrributes.ColAfterElements
    );

    const RowItems = GridGenerator.generate();
    console.debug('::::sysFormfieldList genGrid() RowItems:%o', RowItems);

    for (const RowItem of RowItems) {
        this.addObject(RowItem);
    }
}


//------------------------------------------------------------------------------
//- METHOD "getFormItemByKeyID"
//------------------------------------------------------------------------------

sysFormfieldList.prototype.getFormItemByKeyID = function(KeyID)
{
    for (const FormItem of this.FormfieldItems)
    {
        if (FormItem.KeyID == KeyID)
        {
            return FormItem;
        }
    }
    return null;
}


//------------------------------------------------------------------------------
//- METHOD "getServiceData"
//------------------------------------------------------------------------------

sysFormfieldList.prototype.getServiceData = function()
{
    RPC = new sysCallXMLRPC(this.DataURL);
    RPC.setRequestType('POST');
    RPC.Request(this);
}


//------------------------------------------------------------------------------
//- METHOD "callbackXMLRPCAsync"
//------------------------------------------------------------------------------

sysFormfieldList.prototype.callbackXMLRPCAsync = function()
{
    const ProgressBarObj = this.ParentObject.ProgressBarObj;
    ProgressBarObj.RuntimeSetDataFunc(100);
    setTimeout(this.callbackXMLRPCAsyncHideProgress, 2000, ProgressBarObj);

    for (const FormItem of this.FormfieldItems) {
        if (typeof FormItem.RuntimeSetDataFunc === 'function') {
            console.debug('::sysFormfieldList callbackXMLRPCAsync() KeyID:%s XMLRPCData:%o', FormItem.KeyID, this.XMLRPCResultData);
            FormItem.RuntimeSetDataFunc(this.XMLRPCResultData[0][FormItem.KeyID]);
        }
    }

    this.enableDOMElementRecursive();
}


//------------------------------------------------------------------------------
//- METHOD "callbackXMLRPCAsyncHideProgress"
//------------------------------------------------------------------------------

sysFormfieldList.prototype.callbackXMLRPCAsyncHideProgress = function(ProgressBarObj)
{
    ProgressBarObj.VisibleState = 'hidden';
    ProgressBarObj.setDOMVisibleState();
}


//------------------------------------------------------------------------------
//- METHOD "validate"
//------------------------------------------------------------------------------

sysFormfieldList.prototype.validate = function()
{
    const Attributes = this.JSONConfig.Attributes;

    console.debug('::validate Attributes:%o', Attributes);

    const ErrorContainerID = Attributes.ErrorContainer;
    const ErrorObj = sysFactory.getObjectByID(ErrorContainerID);

    let ValidateStatus = true;
    let FirstValidateErrorItem = null;

    console.debug('::validate ErrorContainerID:%s ErrorObj:%o', ErrorContainerID, ErrorObj);

    if (ErrorObj !== undefined)
    {
        ErrorObj.reset();

        let ErrorDisplayText;
        let ErrorDetailDisplayText;

        // ----------------------------------------------------------------
        // - form item validate
        // ----------------------------------------------------------------

        let ValidateError;
        let ErrorCount = 0;

        for (const FormItem of this.FormfieldItems)
        {
            const FormAttributes = FormItem.JSONConfig.Attributes;
            const TxtID = FormAttributes.ValidateErrorTextID;
            const ErrorDisplayTextID = (TxtID !== undefined) ? TxtID : 'TXT.SYS.ERROR.FORMVALIDATE.DEFAULT';
            console.debug('::validate FormValidateErrorTextID:%s', ErrorDisplayTextID);
            const RetValue = FormItem.validate();
            console.debug('::validate RetValue:%s', RetValue);

            if (typeof RetValue == 'object' && RetValue['Error'] == true) {
                ErrorDetailDisplayText = RetValue['Message'];
                ValidateError = RetValue['Error'];
            }
            else {
                ValidateError = RetValue;
            }

            if (ValidateError == true) {
                ValidateStatus = false;
                if (ErrorCount == 0) {
                    ErrorDisplayText = sysFactory.getText(ErrorDisplayTextID);
                    FirstValidateErrorItem = FormItem;
                }
                ErrorCount++;
            }
        }

        //- set style on first detected error item
        if (FirstValidateErrorItem != null) {
            FirstValidateErrorItem.addDOMElementStyle(
                FirstValidateErrorItem.StyleValidateFailFirst
            );
        }

        // ----------------------------------------------------------------
        // - group validate
        // ----------------------------------------------------------------

        if (Attributes.GroupValidate !== undefined && ValidateError == false)
        {
            for (GroupItem of Attributes.GroupValidate)
            {
                const GTxtID = GroupItem.ValidateErrorTextID;
                const GroupErrorDisplayTextID = (GTxtID !== undefined) ? GTxtID : 'TXT.SYS.ERROR.FORMVALIDATE.DEFAULT';

                console.debug('GroupValidate:%o', GroupItem);

                const GroupFunction = GroupItem.FunctionRef;
                let FormValidateObjects = new Array();

                for (FormID of GroupItem.ObjectIDs)
                {
                    const FormValidateObj = this.getFormItemByKeyID(FormID);
                    if (FormValidateObj !== null) {
                        FormValidateObjects.push(FormValidateObj);
                    }
                }

                const Result = this.ValidateGroupObj.validate(
                    GroupFunction,
                    FormValidateObjects
                );

                console.debug('::sysFormfieldList validate() GroupValidate Result:%o', Result);

                let ProcessResult = Object();

                if (Result !== undefined && typeof Result !== 'object') {
                    ProcessResult.Error = Result;
                    ProcessResult.Message = '';
                }
                else {
                    ProcessResult = Result;
                }

                if (ProcessResult.Error === true) {
                    ErrorDisplayText = sysFactory.getText(GroupErrorDisplayTextID);
                    ErrorDetailDisplayText = ProcessResult.Message;
                    ValidateStatus = false;
                }
            }
        }

        // ----------------------------------------------------------------
        // - check validate status
        // ----------------------------------------------------------------

        console.debug('::validate ValidateStatus:%s', ValidateStatus);
        if (ValidateStatus == false)
        {
            console.debug('ErrorObj:%o', ErrorObj);
            ErrorObj.displayError(ErrorDisplayText, ErrorDetailDisplayText);
        }
        else {
            for (const FormItem of this.FormfieldItems) {
                FormItem.clearStyle();
            }
        }
    }

    return ValidateStatus;
}
