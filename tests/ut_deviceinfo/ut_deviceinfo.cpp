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
#include <QtTest>

#include "deviceinfo.h"

class UtDeviceInfo : public QObject
{
    Q_OBJECT

private slots:
    void init();

    void wlanByName();
    void wlanByDevType();
    void wlanByWirelessDirectory();
    void wlanNamePreferred();
    void noWlan();
    void realSysfsFile();

private:
    void addInterface(const QString &name, const QString &devType, bool wireless, const QString &address);
    void writeFile(const QString &path, const QByteArray &content);

    QString m_netDir;
};

void UtDeviceInfo::init()
{
    QDir root(QStringLiteral(SYSTEMSETTINGS_TEST_ROOT));
    QVERIFY(root.removeRecursively());
    m_netDir = root.filePath(QStringLiteral("sys/class/net"));
    QVERIFY(QDir().mkpath(m_netDir));
}

void UtDeviceInfo::writeFile(const QString &path, const QByteArray &content)
{
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(content);
}

// A network interface as the kernel shows it in /sys/class/net/NAME
void UtDeviceInfo::addInterface(const QString &name, const QString &devType, bool wireless, const QString &address)
{
    QDir dir(m_netDir);
    QVERIFY(dir.mkpath(name));
    QByteArray uevent;
    if (!devType.isEmpty())
        uevent += "DEVTYPE=" + devType.toLatin1() + "\n";
    uevent += "INTERFACE=" + name.toLatin1() + "\nIFINDEX=2\n";
    writeFile(dir.filePath(name + QStringLiteral("/uevent")), uevent);
    writeFile(dir.filePath(name + QStringLiteral("/address")), address.toLatin1() + "\n");
    if (wireless)
        QVERIFY(dir.mkpath(name + QStringLiteral("/wireless")));
}

void UtDeviceInfo::wlanByName()
{
    addInterface(QStringLiteral("usb0"), QStringLiteral("gadget"), false, QStringLiteral("02:00:00:00:00:01"));
    addInterface(QStringLiteral("wlan0"), QStringLiteral("wlan"), true, QStringLiteral("02:00:00:00:00:02"));
    DeviceInfo info(true);
    QCOMPARE(info.wlanMacAddress(), QStringLiteral("02:00:00:00:00:02"));
}

// The PinePhone: systemd names the onboard WLAN wld0
void UtDeviceInfo::wlanByDevType()
{
    addInterface(QStringLiteral("usb0"), QStringLiteral("gadget"), false, QStringLiteral("02:00:00:00:00:01"));
    addInterface(QStringLiteral("wld0"), QStringLiteral("wlan"), true, QStringLiteral("02:00:00:00:00:03"));
    DeviceInfo info(true);
    QCOMPARE(info.wlanMacAddress(), QStringLiteral("02:00:00:00:00:03"));
}

void UtDeviceInfo::wlanByWirelessDirectory()
{
    addInterface(QStringLiteral("eth0"), QString(), false, QStringLiteral("02:00:00:00:00:01"));
    addInterface(QStringLiteral("wlp1s0"), QString(), true, QStringLiteral("02:00:00:00:00:04"));
    DeviceInfo info(true);
    QCOMPARE(info.wlanMacAddress(), QStringLiteral("02:00:00:00:00:04"));
}

// Android based devices have a p2p0 interface next to wlan0; the address of wlan0 stays the one shown
void UtDeviceInfo::wlanNamePreferred()
{
    addInterface(QStringLiteral("p2p0"), QStringLiteral("wlan"), true, QStringLiteral("02:00:00:00:00:05"));
    addInterface(QStringLiteral("wlan0"), QStringLiteral("wlan"), true, QStringLiteral("02:00:00:00:00:06"));
    DeviceInfo info(true);
    QCOMPARE(info.wlanMacAddress(), QStringLiteral("02:00:00:00:00:06"));
}

void UtDeviceInfo::noWlan()
{
    addInterface(QStringLiteral("eth0"), QString(), false, QStringLiteral("02:00:00:00:00:01"));
    addInterface(QStringLiteral("usb0"), QStringLiteral("gadget"), false, QStringLiteral("02:00:00:00:00:02"));
    DeviceInfo info(true);
    QCOMPARE(info.wlanMacAddress(), QString());
}

// A real sysfs uevent reports a size larger than its text; reading it must end
void UtDeviceInfo::realSysfsFile()
{
    if (!QFile::exists(QStringLiteral("/sys/class/net/lo/uevent")))
        QSKIP("no sysfs in this environment");
    QVERIFY(QFile::link(QStringLiteral("/sys/class/net/lo"), QDir(m_netDir).filePath(QStringLiteral("lo"))));
    DeviceInfo info(true);
    QCOMPARE(info.wlanMacAddress(), QString());
}

QTEST_GUILESS_MAIN(UtDeviceInfo)

#include "ut_deviceinfo.moc"
