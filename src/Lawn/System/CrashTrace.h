#ifndef __CRASHTRACE_H__
#define __CRASHTRACE_H__

// Crash-diagnosis aid for Apple and Android: keeps a short ring of "breadcrumb" notes and
// the name of the activity currently running. Fatal signals are written with a raw backtrace
// to Documents on Apple platforms and the app-specific external files directory on Android.
namespace CrashTrace
{
	void Install();									// once, at startup
	void Note(const char* theFormat, ...);			// add a breadcrumb
	void SetPhase(const char* thePhase);			// current activity (cheap)
	const char* GetPhase();

	// Sets a phase for the duration of a scope and restores the previous one afterwards.
	class Phase
	{
	public:
		explicit Phase(const char* thePhase) : mPrevious(GetPhase()) { SetPhase(thePhase); }
		~Phase() { SetPhase(mPrevious); }
	private:
		const char* mPrevious;
	};
}

#endif
