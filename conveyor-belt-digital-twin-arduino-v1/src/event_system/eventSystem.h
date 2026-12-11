#ifndef EVENTSYSTEM_H
#define EVENTSYSTEM_H 

typedef void (*eventHandler)(void*);
typedef unsigned char uint8_t;
#define MAX_LISTENERS 10
#define MAX_EVENTS MAX_LISTENERS*EVENT_COUNT

enum EventID : uint8_t {
	BUTTON_EVENT,
	SENSORE_EVENT,
	POTENTIOMETER_EVENT,
	RX_EVENT,
	TX_EVENT,
	DISCONNECTED,
	DISCONNECTING,
	CONNECTING,
	CONNECTED,
	PAUSE,
	TIMEOUT,
	WORKING,
	EVENT_COUNT //must be last ! 
};

class eventSystem
{
private:

    inline static int count = 0;
   	//event id(type)	function id (button10_func)
	inline static eventHandler _listeners[EVENT_COUNT][MAX_LISTENERS];
	//eatch count have number to indicate how mutch slots are free in every [EVENT_COUNT]
	inline static int _countListeners[EVENT_COUNT];

	// Prevent instantiation by making the constructor private
 	eventSystem() = default;
	
public:
	static void init(){
		for (int i = 0; i < EVENT_COUNT; i++) {
            for (int j = 0; j < MAX_LISTENERS; j++) {
			    _listeners[i][j] = nullptr;
		    }
        }
	}

	static void onExit(){
		//hope this works
        for (int i = 0; i < EVENT_COUNT; i++) {
            for (int j = 0; j < MAX_LISTENERS; j++) {
			    if(_listeners[i][j] != nullptr){
                    delete _listeners[i];
                }
		    }
        }

		for (int i = 0; i < EVENT_COUNT; i++) { 
			delete _listeners;
		}
	}

    
    static void SubscribeEvent(eventHandler event, EventID id) {
        if (MAX_LISTENERS > _countListeners[id]) {
		    _listeners[id][_countListeners[id]++] = event;
	    }
    	//TODO: else throw error
    }
	
    static void UnsubscribeEvent(eventHandler event, EventID id){
        //TODO: finish the basic thing //?
    	if (MAX_LISTENERS > _countListeners[id]) {
    		for (int i = 0; i < _countListeners[id]; i++) {
    			if (_listeners[id][i] = event) {
    				_listeners[id][i] = nullptr;
    
    				//shift left
    				for (int j = i; j < _countListeners[id]; j++) {
    					_listeners[id][j] = _listeners[id][j + 1];
    				}
    
    				_countListeners[id]--;
    				return;
    			}
    		}
    	}
    }

	//this will trigger all functions. TODO: Make it more automatic -> abstruct eventClass -> id
	static void trigger(EventID id, void* data) {
		for (int i = 0; i < _countListeners[id]; i++) {
			if (_listeners[id][_countListeners[i]] != nullptr)
				_listeners[id][_countListeners[i]](data);
		}
	}
   
};



#endif