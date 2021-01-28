#include "serialportreader.h"

void SerialPortReader::readSerial()
{
    QByteArray data = serialPort->readAll();
    QTextStream console_out(stdout);
    console_out << QString::fromLocal8Bit(data) << Qt::endl;

    if(logsSerial.isOpen())
    {
        QTextStream stream(&logsSerial);
        stream << "[" << QTime::currentTime().toString("hh:mm:ss:zzz") << "] " << QString::fromLocal8Bit(data) << Qt::endl;
    }
}

SerialPortReader::SerialPortReader(Settings portSettings, QObject *parent) : QObject(parent)
{
     serialPort = nullptr;
     serialPort = new QSerialPort(this);
     this->portSettings = portSettings;

     connect(serialPort, &QSerialPort::readyRead, this, &SerialPortReader::readSerial);
}

bool SerialPortReader::openPort()
{
    serialPort->setPortName(portSettings.name);
    serialPort->setBaudRate(portSettings.baudRate);

    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setParity(QSerialPort::NoParity);
    serialPort->setStopBits(QSerialPort::OneStop);
    serialPort->setFlowControl(QSerialPort::NoFlowControl);

    if(serialPort->open(QIODevice::ReadOnly))
    {
        logsSerial.open(QIODevice::WriteOnly);
        return true;
    }
    return false;
}

void SerialPortReader::closePort()
{
    if(serialPort->isOpen())
        serialPort->close();
    if(logsSerial.isOpen())
        logsSerial.close();
}

QString SerialPortReader::getErrorString()
{
    return serialPort->errorString();;
}

void SerialPortReader::setLogDir(QString dir)
{
    QString currentTime = QTime::currentTime().toString("hh:mm");

    if(!dir.endsWith("/"))
        dir.append("/");

    logsDir = QDir(dir+currentTime+".log");

    logsSerial.setFileName(logsDir.path());
}
