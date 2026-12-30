#ifndef USBCAMERAWIDGET_H
#define USBCAMERAWIDGET_H

#include <QOpenGLWidget>
#include "CameraWorker.h"
#include "qprocess.h"
#include "qsvgrenderer.h"
#include "qtcpserver.h"
#include "qtcpsocket.h"
#include <QTimer>
#include <QThread>
//#include "qlabel.h"

enum ConnectStatus {not_defined, connected, not_connected, not_paired};

class UsbCameraWidget : public QOpenGLWidget
{
    Q_OBJECT

public:
    UsbCameraWidget(QWidget *parent = nullptr);
    ~UsbCameraWidget();
    void startCamera(QString);
    void stopCamera(void);
    void setSound(bool b){isSound = b;}
    void setStream(QString s){urlVk = s;}
    void setCameraParameters(int, int, int, int);

private:

    ConnectStatus connectStatus;

    QThread* thread = NULL;
    QImage image;
    int cameraNumber;
    int _width;
    int _height;
    int fps;

    QTcpSocket socket;
    QTcpSocket* socketVideo;
    QTimer* timer;
    QTimer tmr;
    CameraWorker* worker;
    QTcpServer* serverVideo;
    QString hwDecoder;

    QSvgRenderer renderer;

    //QLabel lblConnect;


    int portConnect;
    int portVideo;
    int portAudio;
    QString device;
    QProcess procSetupPorts1;
    QProcess procSetupPorts2;
    QProcess procSetupPorts3;
    QProcess procFindDevice;

    void setupPorts(void);

    bool isUpdate;
    bool isSound;
    QString urlVk;
    //QImage redImage;
    bool isWorking = false;
    int port;


protected:
    void paintEvent(QPaintEvent *event) override;

public slots:
    void drawFrame(QImage);
    void setHwDecoder(QString s){hwDecoder = s;}

// private slots:
//     void getParameters(void);

signals:
    void sigVideoPacket(packet);
    void sigSoundPacket(packet);
    void sigParams(int, int, int, int);
    void sigCamOff(void);
    void sigIsStream(bool);

};
#endif // USBCAMERAWIDGET_H
