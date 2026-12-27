/**********************************************************************
 *  MX Date/Time application.
 **********************************************************************
 *   Copyright (C) 2019 by AK-47
 *   Licensed under the Apache License, Version 2.0 (the "License");
 *   you may not use this file except in compliance with the License.
 *   You may obtain a copy of the License at
 *
 *       http://www.apache.org/licenses/LICENSE-2.0
 *
 *   Unless required by applicable law or agreed to in writing, software
 *   distributed under the License is distributed on an "AS IS" BASIS,
 *   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *   See the License for the specific language governing permissions and
 *   limitations under the License.
 *
 * This file is part of mx-datetime.
 **********************************************************************/

#ifndef DATETIME_H
#define DATETIME_H

#include <QByteArray>
#include <QDateTime>
#include <QDialog>
#include <QString>
#include <QTableWidgetItem>
#include <QTimeEdit>
#include <QTimer>

#include <optional>

// QTimeEdit subclassing just to stop the cursor and selection jumping every second.
class MTimeEdit : public QTimeEdit
{
    Q_OBJECT
public:
    explicit MTimeEdit(QWidget *parent = nullptr)
        : QTimeEdit(parent)
    {
    }
    void updateDateTime(const QDateTime &dateTime);
};

// This #include must come after the MTimeEdit class.
#include "ui_datetime.h"

class MXDateTime : public QDialog, private Ui::MXDateTime
{
    Q_OBJECT

public:
    explicit MXDateTime(QWidget *parent = nullptr);

private:
    QTimer updater;
    bool clockLock = false;
    bool changedServers = false;
    bool chronyNeedsRestart = false;
    unsigned int loadedTabs = 0;
    int dateDelta = 0;
    qint64 timeDelta = 0;
    int zoneDelta = 0;
    bool zoneIdChanged = false;
    QString pendingTimeZoneFile;
    enum InitSystem { SystemV, OpenRC, SystemD } sysInit = SystemV;
    QList<QByteArray> zones;
    bool enabledNTP {};
    bool serviceChangePending = false;
    std::optional<bool> isHardwareUTC;
    bool hardwareModePending = false;
    QByteArray inlineSources;
    bool updating = false;

    void startup();
    void setClockLock(bool locked);
    bool execute(const QString &program, const QStringList &arguments = QStringList(), QByteArray *output = nullptr,
                 QByteArray *error = nullptr, const QByteArray &input = {});
    bool runHelper(const QStringList &arguments, QByteArray *output = nullptr, QByteArray *error = nullptr,
                   const QByteArray &input = {});
    bool installManagedFileAsRoot(const QByteArray &content, const QString &destinationPath,
                                  QByteArray *error = nullptr);
    bool setHwclockModeAsRoot(bool utc, QByteArray *error = nullptr);
    bool setLocaltimeLinkAsRoot(const QString &timeZone, QByteArray *error = nullptr);
    bool writeTimeZoneAsRoot(const QString &timeZone, QByteArray *error = nullptr);
    void loadTab(int index);
    void update();
    void loadDateTime();
    bool saveDateTime();
    void transferTime(const QString &action, const QString &from, const QString &to);
    void readHardwareClock();
    bool saveHardwareClock();
    QTableWidgetItem *addServerRow(bool enabled, const QString &type, const QString &address, const QString &options);
    void moveServerRow(int movement);
    bool validateServerList();
    void loadNetworkTime();
    bool saveNetworkTime();
    bool showSaveError(const QString &message, const QByteArray &details);
    QString systemdChronyUnit();
    std::optional<bool> chronyRunning(QByteArray &error);
    bool loadSources(const QString &filename, QByteArray *activeLines = nullptr);

    // Slots

    void timeAreaIndexChanged(int index);
    void timeZoneIndexChanged(int index);
    void calendarSelectionChanged();
    void timeEditDateTimeChanged(const QDateTime &dateTime);

    void hardwareAdjustClicked();
    void systemToHardwareClicked();
    void hardwareToSystemClicked();

    void syncNowClicked();
    void serversItemSelectionChanged();
    void serverAddClicked();
    void serverRemoveClicked();
    void serverRowChanged();

    void aboutClicked();
    static void helpClicked();
    void applyClicked();
};

#endif // DATETIME_H
