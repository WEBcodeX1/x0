//-------1---------2---------3---------4---------5---------6---------7--------//
//- Copyright WEB/codeX, clickIT 2011 - 2026                                 -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//-                                                                          -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//- SYSTEM "Reactor"                                                         -//
//-------1---------2---------3---------4---------5---------6---------7--------//
//-                                                                          -//
//-                                                                          -//
//-                                                                          -//
//-------1---------2---------3---------4---------5---------6---------7--------//


//------------------------------------------------------------------------------
//- CONSTRUCTOR "sysEvent"
//------------------------------------------------------------------------------

function sysEvent(EventID, CallbackFunction, EventSelector, ObjectRef)
{
    this.ID                 = EventID;
    this.CallbackFunction   = CallbackFunction;
    this.EventSelector      = EventSelector;
    this.ObjectRef          = ObjectRef;
}


//------------------------------------------------------------------------------
//- CONSTRUCTOR "sysReactor"
//------------------------------------------------------------------------------

function sysReactor()
{
    this.Events = new Array();
}


//------------------------------------------------------------------------------
//- METHOD "registerEvent"
//------------------------------------------------------------------------------

sysReactor.prototype.registerEvent = function(Attributes, CallbackFunction, ObjectRef)
{
    const Events = Attributes.OnEvent.Events;

    console.debug('::sysReactor registerEvent() Attributes:%o Events:%o CallbackFunction:%o', Attributes, Events, CallbackFunction);

    for (const EventItem of Events)
    {
        let EventID = undefined;
        let EventSelector = undefined;

        if (typeof EventItem === 'object') {
            EventID = EventItem['EventID'];
            EventSelector = EventItem['EventSelector'];
        }
        else {
            EventID = EventItem;
        }

        console.debug('::sysReactor registerEvent() push EventID:%s EventSelector:%s', EventID, EventSelector);

        this.Events.push(
            new sysEvent(EventID, CallbackFunction, EventSelector, ObjectRef)
        );
    }
}


//------------------------------------------------------------------------------
//- METHOD "dispatchEvent"
//------------------------------------------------------------------------------

sysReactor.prototype.dispatchEvent = function(EventID, EventSelector)
{
    console.debug('::sysReactor dispatchEvent() EventID:%s Selector:%s Events:%o', EventID, EventSelector, this.Events);

    for (const EventObj of this.Events)
    {
        console.debug('::sysReactor dispatchEvent() check EventObj.ID:%s EventID:%s', EventObj.ID, EventID);
        if (EventObj.ID == EventID && EventObj.EventSelector == EventSelector)
        {
            console.debug('::sysReactor dispatchEvent() executing callback function.');
            EventObj.CallbackFunction(EventObj.ObjectRef);
        }
    }
}


//------------------------------------------------------------------------------
//- METHOD "fireEvents"
//------------------------------------------------------------------------------

sysReactor.prototype.fireEvents = function(FireEvents)
{
    console.debug('::sysReactor fireEvents() Events Array:%o', FireEvents);
    if (FireEvents !== undefined) {
        for (const EventID of FireEvents) {
            sysFactory.Reactor.dispatchEvent(EventID);
        }
    }
}
