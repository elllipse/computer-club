
#ifndef SESSIONOBSERVER_H
#define SESSIONOBSERVER_H

class SessionObserver
{
public:
    virtual ~SessionObserver();

    virtual void onSessionUpdated(int sessionId,
                                  double currentCost,
                                  bool active) = 0;
};

#endif // SESSIONOBSERVER_H
