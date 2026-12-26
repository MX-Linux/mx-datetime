/**********************************************************************
 *  Chrony configuration parsing tests.
 **********************************************************************
 *   Copyright (C) 2026 by MX Authors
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

#include <QTest>

#include "chronypaths.h"

using namespace Qt::StringLiterals;

class TestChronyPaths : public QObject {
    Q_OBJECT

private slots:
    void sourceDirectoriesPreserveSearchOrder() {
        const auto dirs = Chrony::sourceDirectories(
            "  SourceDir\t/run/chrony-dhcp   /etc/chrony/sources.d\t/etc/chrony.d  \r\n");
        QCOMPARE(dirs, QStringList({u"/run/chrony-dhcp"_s, u"/etc/chrony/sources.d"_s, u"/etc/chrony.d"_s}));
    }

    void ignoreDisabledAndUnrelatedDirectives() {
        QVERIFY(Chrony::sourceDirectories("  # sourcedir /etc/old").isEmpty());
        QVERIFY(Chrony::sourceDirectories("confdir /etc/chrony/conf.d").isEmpty());
        QVERIFY(Chrony::sourceDirectories("sourcedir-extra /etc/other").isEmpty());
        QVERIFY(Chrony::sourceDirectories("sourcedir \t\n").isEmpty());
    }
};

QTEST_GUILESS_MAIN(TestChronyPaths)
#include "test_chronypaths.moc"
