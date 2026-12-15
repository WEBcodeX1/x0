//-------1---------2---------3---------4---------5---------6---------7--------//
//- Copyright WEB/codeX, clickIT 2011 - 2026                                 -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//-                                                                          -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//- SYSTEM "ServiceConnector"                                                -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//-                                                                          -//
//-                                                                          -//
//-                                                                          -//
//-------1---------2---------3---------4---------5---------6---------7--------//


//------------------------------------------------------------------------------
//- CONSTRUCTOR "ServiceConnector"
//------------------------------------------------------------------------------

function sysServiceConnector()
{
    this.ObjectType         = 'ServiceConnector'                //- Object Type
    this.ChildObjects       = new Array();                      //- Child Objects
}

sysServiceConnector.prototype = new sysBaseObject();


//------------------------------------------------------------------------------
//- METHOD "init"
//------------------------------------------------------------------------------

sysServiceConnector.prototype.init = function()
{
    this.ProgressBarObj = new sysObjProgressBar();
    this.ProgressBarObj.ObjectID = 'Progress' + this.ObjectID;

    this.ProgressBarObj.JSONConfig = {
        "Attributes": {
            "Value": 0
        }
    }

    this.ProgressBarObj.init();

    this.addObject(this.ProgressBarObj);
}


//------------------------------------------------------------------------------
//- METHOD "connect"
//------------------------------------------------------------------------------

sysServiceConnector.prototype.connect = function()
{
    console.debug('::sysServiceConnector connect() called');
    const DstObject = this.getChildObjectByIndex(1);
    console.debug('::sysServiceConnector connect() ChildObjects:%o DstObject:%o', this.ChildObjects, DstObject);
    try {
        DstObject.ServiceConnector = this;
        this.ServiceConnectorDstObject = DstObject;
        sysFactory.Reactor.registerEvent(
            this.JSONConfig.Attributes, this.EventCallback, this
        );
    }
    catch(err) {
        console.debug('::sysServiceConnector connect() err:%s', err);
    }
}


//------------------------------------------------------------------------------
//- METHOD "EventCallback"
//------------------------------------------------------------------------------

sysServiceConnector.prototype.EventCallback = function(ObjectRef)
{
    const Attributes = ObjectRef.JSONConfig.Attributes;
    const DstObject = ObjectRef.ServiceConnectorDstObject;

    console.debug('::sysServiceConnector EventCallback() Attributes:%o ObjectRef:%o', Attributes, ObjectRef);

    DstObject.processSourceObjects();
    DstObject.DataURL = Attributes.OnEvent.ServiceCall;

    //- add backend service identifier
    DstObject.PostRequestData.addServiceProperty(
        'BackendServiceID',
        Attributes.OnEvent.ServiceID
    );

    //- re-enable / reset progress bar
    ObjectRef.ProgressBarObj.VisibleState = 'visible';
    ObjectRef.ProgressBarObj.setDOMVisibleState();
    ObjectRef.ProgressBarObj.RuntimeSetDataFunc(0);

    //- process destination object related tasks
    const DstObjAttributes = DstObject.JSONConfig.Attributes;
    if (DstObjAttributes !== undefined)
    {
        if (DstObjAttributes.OnUpdateSwitchScreen !== undefined)
        {
            sysFactory.switchScreen(DstObject.ScreenObject.ScreenID);
        }
        if (DstObjAttributes.OnUpdateDisable !== undefined)
        {
            DstObject.disableDOMElementRecursive();
        }
    }

    DstObject.getServiceData();
}
