#include <Windows.h>
#include <SimConnect.h>
#include <comdef.h>
#include <tchar.h>

#pragma comment (lib, "SimConnect.lib")
#pragma comment (lib, "Ws2_32.lib")
#pragma comment (lib, "Shlwapi.lib")


class CDemoNotifyGroup
{
public:
    CDemoNotifyGroup () :
        m_hSimConnect (NULL),
        m_bQuit       (false)
    {
    }

    void Run ()
    {
        HRESULT hr = SimConnect_Open (&m_hSimConnect, "DemoNotifyGroup", NULL, 0, 0, 0);
        if (SUCCEEDED (hr))
        {
            _tprintf (
                _T("Connected to sim! Press:\n")
                _T("  R to reproduce the issue\n")
                _T("  X to quit\n")
            );

            // Create private events
            SimConnect_MapClientEventToSimEvent (m_hSimConnect, EVENT_ID_REPRODUCE);
            SimConnect_MapClientEventToSimEvent (m_hSimConnect, EVENT_ID_QUIT);

            // Assign the private events to a notification group
            SimConnect_AddClientEventToNotificationGroup (m_hSimConnect, NOTIFY_GROUP_ID_KEYBOARD, EVENT_ID_REPRODUCE);
            SimConnect_AddClientEventToNotificationGroup (m_hSimConnect, NOTIFY_GROUP_ID_KEYBOARD, EVENT_ID_QUIT);

            // Link the private events to keyboard keys
            SimConnect_MapInputEventToClientEvent (m_hSimConnect, INPUT_GROUP_ID_KEYBOARD, "R", EVENT_ID_REPRODUCE);
            SimConnect_MapInputEventToClientEvent (m_hSimConnect, INPUT_GROUP_ID_KEYBOARD, "X", EVENT_ID_QUIT);

            // Turn on notifications for the private events
            SimConnect_SetInputGroupState (m_hSimConnect, NOTIFY_GROUP_ID_KEYBOARD, SIMCONNECT_STATE_ON);

            // Create events for reproducing the notify group issue
            SimConnect_MapClientEventToSimEvent (m_hSimConnect, EVENT_ID_AXIS_AILERONS_SET, "AXIS_AILERONS_SET");
            SimConnect_MapClientEventToSimEvent (m_hSimConnect, EVENT_ID_AXIS_ELEVATOR_SET, "AXIS_ELEVATOR_SET");

            // Dispatch loop
            while (!m_bQuit)
            {
                SimConnect_CallDispatch (m_hSimConnect, DispatchProc_, this);
                Sleep (1);
            }

            SimConnect_Close (m_hSimConnect);
        }
        else
        {
            _com_error error (hr);
            _tprintf (_T("Failed to connect to sim: %s\n"), error.ErrorMessage ());
        }
    }

private:
    enum EVENT_ID : SIMCONNECT_CLIENT_EVENT_ID
    {
        EVENT_ID_REPRODUCE,
        EVENT_ID_QUIT,
        EVENT_ID_AXIS_AILERONS_SET,
        EVENT_ID_AXIS_ELEVATOR_SET
    };

    enum NOTIFY_GROUP_ID : SIMCONNECT_NOTIFICATION_GROUP_ID
    {
        NOTIFY_GROUP_ID_KEYBOARD,
        NOTIFY_GROUP_ID_REPRODUCE
    };

    enum INPUT_GROUP_ID : SIMCONNECT_INPUT_GROUP_ID
    {
        INPUT_GROUP_ID_KEYBOARD
    };


    void CALLBACK DispatchProc (SIMCONNECT_RECV* pData,
                                DWORD            cbData)
    {
        switch (pData->dwID)
        {
            case SIMCONNECT_RECV_ID_OPEN:
            {
                SIMCONNECT_RECV_OPEN* pOpen = (SIMCONNECT_RECV_OPEN*)pData;
                _tprintf (_T("OPEN message received: Connceted to %S version %u.%u.\n"),
                          pOpen->szApplicationName, pOpen->dwApplicationVersionMajor, pOpen->dwApplicationVersionMinor);
                break;
            }

            case SIMCONNECT_RECV_ID_EVENT:
            {
                SIMCONNECT_RECV_EVENT* evt = (SIMCONNECT_RECV_EVENT*)pData;

                switch (evt->uEventID)
                {
                    case EVENT_ID_REPRODUCE:
                    {
                        SimConnect_AddClientEventToNotificationGroup (m_hSimConnect, NOTIFY_GROUP_ID_REPRODUCE, EVENT_ID_AXIS_AILERONS_SET);
                        SimConnect_AddClientEventToNotificationGroup (m_hSimConnect, NOTIFY_GROUP_ID_REPRODUCE, EVENT_ID_AXIS_ELEVATOR_SET);

                        SimConnect_ClearNotificationGroup (m_hSimConnect, NOTIFY_GROUP_ID_REPRODUCE);

                        SimConnect_AddClientEventToNotificationGroup (m_hSimConnect, NOTIFY_GROUP_ID_REPRODUCE, EVENT_ID_AXIS_AILERONS_SET);
                        SimConnect_AddClientEventToNotificationGroup (m_hSimConnect, NOTIFY_GROUP_ID_REPRODUCE, EVENT_ID_AXIS_ELEVATOR_SET);

                        SimConnect_ClearNotificationGroup (m_hSimConnect, NOTIFY_GROUP_ID_REPRODUCE);
                        break;
                    }

                    case EVENT_ID_QUIT:
                        _tprintf (_T("QUIT key pressed.\n"));
                        m_bQuit = true;
                        break;
                }
                break;
            }

            case SIMCONNECT_RECV_ID_QUIT:
                _tprintf (_T("Simulator quit received.\n"));
                m_bQuit = true;
                break;

            case SIMCONNECT_RECV_ID_EXCEPTION:
            {
                SIMCONNECT_RECV_EXCEPTION* pEx = (SIMCONNECT_RECV_EXCEPTION*)pData;
                _tprintf (_T("Exception! Code=%u, Message=%s\n"),
                          pEx->dwException, GetExceptionStr ((SIMCONNECT_EXCEPTION)pEx->dwException));
                break;
            }
        }
    }

    /**
     * Static method that calls the instance, which is passed as the context.
     */
    static void CALLBACK DispatchProc_ (SIMCONNECT_RECV* pData,
                                        DWORD            cbData,
                                        void*            pContext)
    {
        CDemoNotifyGroup* pThis = (CDemoNotifyGroup*)pContext;
        pThis->DispatchProc (pData, cbData);
    }

    const TCHAR* GetExceptionStr (SIMCONNECT_EXCEPTION exception)
    {
        switch (exception)
        {
            case SIMCONNECT_EXCEPTION_NONE:                                 return _T("None");
            case SIMCONNECT_EXCEPTION_ERROR:                                return _T("Error");
            case SIMCONNECT_EXCEPTION_SIZE_MISMATCH:                        return _T("Size Mismatch");
            case SIMCONNECT_EXCEPTION_UNRECOGNIZED_ID:                      return _T("Unrecognized Id");
            case SIMCONNECT_EXCEPTION_UNOPENED:                             return _T("Unopened");
            case SIMCONNECT_EXCEPTION_VERSION_MISMATCH:                     return _T("Version Mismatch");
            case SIMCONNECT_EXCEPTION_TOO_MANY_GROUPS:                      return _T("Too Many Groups");
            case SIMCONNECT_EXCEPTION_NAME_UNRECOGNIZED:                    return _T("Name Unrecognized");
            case SIMCONNECT_EXCEPTION_TOO_MANY_EVENT_NAMES:                 return _T("Too Many Event Names");
            case SIMCONNECT_EXCEPTION_EVENT_ID_DUPLICATE:                   return _T("Event Id Duplicate");
            case SIMCONNECT_EXCEPTION_TOO_MANY_MAPS:                        return _T("Too Many Maps");
            case SIMCONNECT_EXCEPTION_TOO_MANY_OBJECTS:                     return _T("Too Many Objects");
            case SIMCONNECT_EXCEPTION_TOO_MANY_REQUESTS:                    return _T("Too Many Requests");
            case SIMCONNECT_EXCEPTION_WEATHER_INVALID_PORT:                 return _T("Weather Invalid Port");
            case SIMCONNECT_EXCEPTION_WEATHER_INVALID_METAR:                return _T("Weather Invalid Metar");
            case SIMCONNECT_EXCEPTION_WEATHER_UNABLE_TO_GET_OBSERVATION:    return _T("Weather Unable to Get Observation");
            case SIMCONNECT_EXCEPTION_WEATHER_UNABLE_TO_CREATE_STATION:     return _T("Weather Unable to Create Station");
            case SIMCONNECT_EXCEPTION_WEATHER_UNABLE_TO_REMOVE_STATION:     return _T("Weather Unable to Remove Station");
            case SIMCONNECT_EXCEPTION_INVALID_DATA_TYPE:                    return _T("Invalid Data Type");
            case SIMCONNECT_EXCEPTION_INVALID_DATA_SIZE:                    return _T("Invalid Data Size");
            case SIMCONNECT_EXCEPTION_DATA_ERROR:                           return _T("Data Error");
            case SIMCONNECT_EXCEPTION_INVALID_ARRAY:                        return _T("Invalid Array");
            case SIMCONNECT_EXCEPTION_CREATE_OBJECT_FAILED:                 return _T("Create Object Failed");
            case SIMCONNECT_EXCEPTION_LOAD_FLIGHTPLAN_FAILED:               return _T("Load Flightplan Failed");
            case SIMCONNECT_EXCEPTION_OPERATION_INVALID_FOR_OBJECT_TYPE:    return _T("Operation Invalid For Object Type");
            case SIMCONNECT_EXCEPTION_ILLEGAL_OPERATION:                    return _T("Illegal Operation");
            case SIMCONNECT_EXCEPTION_ALREADY_SUBSCRIBED:                   return _T("Already Subscribed");
            case SIMCONNECT_EXCEPTION_INVALID_ENUM:                         return _T("Invalid Enum");
            case SIMCONNECT_EXCEPTION_DEFINITION_ERROR:                     return _T("Definition Error");
            case SIMCONNECT_EXCEPTION_DUPLICATE_ID:                         return _T("Duplicate Id");
            case SIMCONNECT_EXCEPTION_DATUM_ID:                             return _T("Datum Id");
            case SIMCONNECT_EXCEPTION_OUT_OF_BOUNDS:                        return _T("Out of Bounds");
            case SIMCONNECT_EXCEPTION_ALREADY_CREATED:                      return _T("Already Created");
            case SIMCONNECT_EXCEPTION_OBJECT_OUTSIDE_REALITY_BUBBLE:        return _T("Object Outside Reality Bubble");
            case SIMCONNECT_EXCEPTION_OBJECT_CONTAINER:                     return _T("Object Container");
            case SIMCONNECT_EXCEPTION_OBJECT_AI:                            return _T("Object AI");
            case SIMCONNECT_EXCEPTION_OBJECT_ATC:                           return _T("Object ATC");
            case SIMCONNECT_EXCEPTION_OBJECT_SCHEDULE:                      return _T("Object Schedule");
            default:                                                        return _T("(Unknown)");
        }
    }


    HANDLE  m_hSimConnect;
    bool    m_bQuit;
};


int __cdecl _tmain (int argc, _TCHAR* argv[])
{
    CDemoNotifyGroup demo;
    demo.Run ();
    return 0;
}
