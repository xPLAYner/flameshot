// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2021-2022 Jeremy Borgman & Contributors

#include "infowindow.h"
#include "./ui_infowindow.h"
#include "core/flameshot.h"
#include "core/flameshotdaemon.h"
#include "core/qguiappcurrentscreen.h"
#include "utils/globalvalues.h"

#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QScreen>

/**
 * @brief The About window, or, given a parent, the content of the Settings
 * window's About tab.
 */
InfoWindow::InfoWindow(QWidget* parent)
  : QWidget(parent)
  , ui(new Ui::InfoWindow)
{
    ui->setupUi(this);

    ui->IconSVG->setPixmap(QPixmap(GlobalValues::iconPath()));
    ui->VersionDetails->setText(GlobalValues::versionInfo());
    ui->OperatingSystemDetails->setText(generateKernelString());

    connect(
      ui->CopyInfoButton, &QPushButton::clicked, this, &InfoWindow::copyInfo);
#if !defined(DISABLE_UPDATE_CHECKER)
    initUpdateCheck();
#endif

    if (!isWindow()) {
        return;
    }
    setAttribute(Qt::WA_DeleteOnClose);
    show();
    // Call show() first, otherwise the correct geometry cannot be fetched for
    // centering the window on the screen
    QRect position = frameGeometry();
    QScreen* screen = QGuiAppCurrentScreen().currentScreen();
    position.moveCenter(screen->availableGeometry().center());
    move(position.topLeft());
}

InfoWindow::~InfoWindow()
{
    delete ui;
}

void InfoWindow::keyPressEvent(QKeyEvent* event)
{
    if (isWindow() && event->key() == Qt::Key_Escape) {
        close();
    } else {
        // In the Settings window, Esc goes on to close that window
        QWidget::keyPressEvent(event);
    }
}

#if !defined(DISABLE_UPDATE_CHECKER)
/**
 * @brief A button that checks for a newer version now, and the answer below it.
 *
 * The check runs in the daemon (the process with the tray icon), so the button
 * is left out of a window opened by `flameshot config`.
 */
void InfoWindow::initUpdateCheck()
{
    if (Flameshot::origin() != Flameshot::DAEMON ||
        FlameshotDaemon::instance() == nullptr) {
        return;
    }

    auto* checkButton = new QPushButton(tr("Check for updates"), this);
    auto* status = new QLabel(this);
    status->setAlignment(Qt::AlignCenter);
    status->setWordWrap(true);
    status->hide();
    ui->verticalLayout->addWidget(checkButton);
    ui->verticalLayout->addWidget(status);

    connect(FlameshotDaemon::instance(),
            &FlameshotDaemon::updateCheckFinished,
            status,
            [status](const QString& result) {
                status->setText(result);
                status->show();
            });
    connect(checkButton, &QPushButton::clicked, this, [status]() {
        status->setText(tr("Checking for updates..."));
        status->show();
        FlameshotDaemon::instance()->checkForUpdatesNow();
    });
}
#endif

QString generateKernelString()
{
    QString kernelVersion =
      QSysInfo::kernelType() + ": " + QSysInfo::kernelVersion() + "\n" +
      QSysInfo::productType() + ": " + QSysInfo::productVersion();
    return kernelVersion;
}

void InfoWindow::copyInfo()
{
    FlameshotDaemon::copyToClipboard(GlobalValues::versionInfo() + "\n" +
                                     generateKernelString());
}
