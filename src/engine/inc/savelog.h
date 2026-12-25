//------------------------------------------------------------------
//
//	FILE	  : savelog.h
//
//	PURPOSE	  : The log of the saved games (shared/savelog.cpp).
//
//------------------------------------------------------------------

#ifndef __SAVELOG_H__
#define __SAVELOG_H__


	void sl_Printf(char *pMsg, ...);
	void sl_Open();
	void sl_Close();

	// The server.dll of KISS 1.12 has no log. Use: SAVE_LOG(("text %d", n)).
	#ifdef LT_CLIENT_BUILD
		#define SAVE_LOG(args)	sl_Printf args
	#else
		#define SAVE_LOG(args)
	#endif

	// The client also writes the load of the objects to the error log
	// (errorlog.cpp). Use: LOAD_LOG((msg, "text %d", n)).
	#ifdef LT_CLIENT_BUILD
		void PrintToErrorLog(char *pMsg);

		#define LOAD_LOG(args) \
		{ \
			char msg[128]; \
			sprintf args; \
			PrintToErrorLog(msg); \
		}
	#else
		#define LOAD_LOG(args)
	#endif


#endif  // __SAVELOG_H__
