/*
 * You may use this file under the terms of the BSD license as follows:
 *
 * "Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *   * Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *   * Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in
 *     the documentation and/or other materials provided with the
 *     distribution.
 *   * Neither the name of Nemo Mobile nor the names of its contributors
 *     may be used to endorse or promote products derived from this
 *     software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE."
 */

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QtTest>

#include "aboutsettings.h"

class UtAboutSettings : public QObject
{
    Q_OBJECT

private slots:
    void init();

    void serialFromRunConfig();
    void serialFromDeviceTree();
    void serialFromAndroidDeviceTree();
    void serialOrder();
    void noSerial();

private:
    void writeFile(const QString &path, const QByteArray &content);

    QDir m_root;
};

void UtAboutSettings::init()
{
    m_root = QDir(QStringLiteral(SYSTEMSETTINGS_TEST_ROOT));
    QVERIFY(m_root.removeRecursively());
    QVERIFY(m_root.mkpath(QStringLiteral(".")));
}

void UtAboutSettings::writeFile(const QString &path, const QByteArray &content)
{
    QString filePath(m_root.filePath(path));
    QVERIFY(QDir().mkpath(QFileInfo(filePath).path()));
    QFile file(filePath);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(content);
}

void UtAboutSettings::serialFromRunConfig()
{
    writeFile(QStringLiteral("run/config/serial"), "ABC123\n");
    AboutSettings settings;
    QCOMPARE(settings.serial(), QStringLiteral("ABC123"));
}

// The PinePhone: the Allwinner SID as a device tree string, which ends with a NUL
void UtAboutSettings::serialFromDeviceTree()
{
    writeFile(QStringLiteral("sys/firmware/devicetree/base/serial-number"), QByteArray("92c085ba32eaa0eb\0", 17));
    AboutSettings settings;
    QCOMPARE(settings.serial(), QStringLiteral("92c085ba32eaa0eb"));
}

void UtAboutSettings::serialFromAndroidDeviceTree()
{
    writeFile(QStringLiteral("sys/firmware/devicetree/base/firmware/android/serialno"), QByteArray("XYZ789\0", 7));
    AboutSettings settings;
    QCOMPARE(settings.serial(), QStringLiteral("XYZ789"));
}

// The files that a device sets up on purpose come before the device tree
void UtAboutSettings::serialOrder()
{
    writeFile(QStringLiteral("run/config/serial"), "ABC123\n");
    writeFile(QStringLiteral("sys/firmware/devicetree/base/serial-number"), QByteArray("92c085ba32eaa0eb\0", 17));
    AboutSettings settings;
    QCOMPARE(settings.serial(), QStringLiteral("ABC123"));
}

void UtAboutSettings::noSerial()
{
    AboutSettings settings;
    QCOMPARE(settings.serial(), QString());
}

QTEST_GUILESS_MAIN(UtAboutSettings)

#include "ut_aboutsettings.moc"
