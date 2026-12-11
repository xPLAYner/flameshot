#include <QSystemTrayIcon>

#pragma once

class QAction;

class TrayIcon : public QSystemTrayIcon
{
    Q_OBJECT
public:
    TrayIcon(QObject* parent = nullptr);
    virtual ~TrayIcon();

#if !defined(DISABLE_UPDATE_CHECKER)
    QAction* appUpdates();
#endif

private:
    void initTrayIcon();
    void initMenu();
    void updateCaptureActionShortcut();

    void startGuiCapture();

    QMenu* m_menu = nullptr;
    QAction* m_captureAction = nullptr;
    QAction* m_quitAction = nullptr;
#if !defined(DISABLE_UPDATE_CHECKER)
    QAction* m_appUpdates = nullptr;
#endif
};
