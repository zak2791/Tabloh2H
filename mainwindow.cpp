#include "mainwindow.h"
#include "pcscreen.h"
#include "qcryptographichash.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QCloseEvent>

#include <QDebug>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setAttribute(Qt::WA_DeleteOnClose);

    lblStatus = new QLabel();
    statusBar()->addWidget(lblStatus);
    winSettings = ui->winSettings;
    winVideoSettings = ui->videoSettings;
    //tvSettings = ui->tvSettings;
    time = ui->setTime;
    actSbros = ui->actSbros;
    video = ui->video;
    no_video = ui->no_video;
    winHelp = ui->winHelp;

    mSettings = ui->settings;

    fileSettings = "settings.ini";


    fileSportsmens = "";

    QAction* openFile = ui->openFile;
    connect(openFile, SIGNAL(triggered()), this, SLOT(openFile()));

    settings = new QSettings(fileSettings, QSettings::IniFormat, this);
    settings->beginGroup("files");
    lastDir = settings->value("lastDir", "").toString();
    QString lFiles = settings->value("listFiles", "").toString();


    lastFiles = ui->mFile->addMenu("Последние файлы");
    closeProg = ui->mFile->addAction("Выход");
    if(lFiles == "")
        lastFiles->setEnabled(false);
    else{
        listFiles = lFiles.split(";");
        foreach(QString str, listFiles){
            if(QFile::exists(str)){
                QAction* act = lastFiles->addAction(str);
                act->setCheckable(true);
                if(str == listFiles.at(0)){
                    act->setChecked(true);
                    fileSportsmens = str;
                }
                connect(act, SIGNAL(triggered()), SLOT(choiceFile()));
            }
            else{
                listFiles.removeOne(str);
            }
        }
        settings->setValue("listFiles", listFiles.join(";"));
    }
    settings->endGroup();

    no_video->setCheckable(true);
    no_video->setObjectName("0");
    video->setCheckable(true);
    video->setObjectName("1");

    connect(no_video, SIGNAL(triggered()), this, SLOT(Variant()));
    connect(video,    SIGNAL(triggered()), this, SLOT(Variant()));

    no_video->setChecked(true);

    hf = new HelpForm;
    connect(winHelp, SIGNAL(triggered()), hf, SLOT(show()));

    QDialog* frmVersion = new QDialog;
    frmVersion->setModal(true);
    uiVersion.setupUi(frmVersion);
    connect(ui->about, SIGNAL(triggered()), frmVersion, SLOT(show()));

    connect(ui->logoRus, SIGNAL(triggered(bool)), this, SLOT(selectLogo(bool)));
    connect(ui->logoEng, SIGNAL(triggered(bool)), this, SLOT(selectLogo(bool)));

    settings->beginGroup("logo");
    if(settings->value("logo", 1).toInt()){
        ui->logoRus->setChecked(true);
        ui->logoEng->setChecked(false);
    }
    else{
        ui->logoRus->setChecked(false);
        ui->logoEng->setChecked(true);
    }
    settings->endGroup();

    //dlg = new QDialog;
    //uiObs.setupUi(dlg);

    //connect(ui->setOBS, SIGNAL(triggered()), dlg, SLOT(show()));

    // settings->beginGroup("obs");
    // int obsPort = settings->value("port", 4455).toInt();
    // QString obsIpAddr = settings->value("ipAddr", "localhost").toString();
    // QString obsPassword = settings->value("password", "").toString();
    // bool turnObs = settings->value("turnObs", false).toBool();
    // settings->endGroup();

    // uiObs.IpAddress->setText(obsIpAddr);
    // uiObs.Password->setText(obsPassword);
    // uiObs.Port->setValue(obsPort);
    // uiObs.cbConnectToOBS->setChecked(turnObs);

    // connect(dlg, SIGNAL(accepted()), this, SLOT(slotAcceptSettingsObs()));
    // connect(dlg, SIGNAL(rejected()), this, SLOT(slotRejectSettingsObs()));

    registration = ui->registration;
    connect(registration, &QAction::triggered, this, &MainWindow::slotRegistration);

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    QProcess process(this);
    // process.setProgram("getmac");
    // process.start();
    // process.waitForFinished (); // Ожидание завершения процесса запуска, тайм-аут 30 с, затем блокировка контакта
    // static QRegularExpression re("^([0-9A-Fa-f]{2}[:-]){5}([0-9A-Fa-f]{2})|([0-9a-fA-F]{4}\\.[0-9a-fA-F]{4}\\.[0-9a-fA-F]{4})$");
    // serialNumberMac = "";
    // static QRegularExpression expr("\\s+");
    // QRegularExpressionMatch match;
    // while(1){
    //     char buf[1024];
    //     qint64 lineLength = process.readLine(buf, sizeof(buf));
    //     if (lineLength == -1) {
    //         break;
    //     }
    //     QString s = QString::fromUtf8(buf);

    //     QList<QString> list = s.split(expr);
    //     foreach(auto each, list){
    //         QRegularExpressionMatch match = re.match(each);
    //         if (match.hasMatch()) {
    //             serialNumberMac = each;
    //             break;
    //         }
    //     }
    // }

    QString s;
    int count = 10;

    process.setProgram("wmic");
    process.setArguments({"bios", "get", "serialnumber"});
    process.start();
    process.waitForFinished (); // Ожидание завершения процесса запуска, тайм-аут 30 с, затем блокировка контакта

    while(--count){
        s = QString::fromLocal8Bit(process.readLine());
        if(s.contains("SerialNumber")){
            serialNumberBios = QString::fromLocal8Bit(process.readLine()).simplified();
            break;
        }
        serialNumberBios = "NO_BIOS";
    }

    process.setArguments({"csproduct", "get", "UUID"});
    process.start();
    process.waitForFinished (); // Ожидание завершения процесса запуска, тайм-аут 30 с, затем блокировка контакта

    count = 10;
    while(--count){
        s = QString::fromLocal8Bit(process.readLine());
        if(s.contains("UUID")){
            serialNumberUuid = QString::fromLocal8Bit(process.readLine()).simplified();
            break;
        }
        serialNumberUuid = "NO_UUID";
    }



    process.close();

    process.start("cmd.exe", {"/c", "vol C:"});
    process.waitForFinished (); // Ожидание завершения процесса запуска, тайм-аут 30 с, затем блокировка контакта

    count = 10;
    serialNumberVolume = "NO_DISK";
    while(--count){
        s = QString::fromLocal8Bit(process.readLine());
        if(s.contains(":")){
            QStringList list = s.split(":");
            if(list.length() == 2)
                serialNumberVolume = list.at(1).simplified();
            break;
        }
    }

    QSettings settings("settings.ini", QSettings::IniFormat);
    settings.beginGroup("code");
    QString hashCode(settings.value("hashCode", "").toString());
    settings.endGroup();

    QString combined = serialNumberBios + "|" + serialNumberUuid + "|" + serialNumberVolume;
    QByteArray hash = QCryptographicHash::hash(combined.toUtf8(), QCryptographicHash::Sha256);
    foreach(QChar each, hash){
        QString s;
        s = QString::number(each.unicode(), 16);
        s = s.length() == 1 ? "0" + s : s;
        serialNumber.append(s);
    }

    // if(codeBios != ""){
    //     readCode = codeBios;
    //     serialNumber = serialNumberBios;
    // }
    // else if(codeMacAddr != ""){
    //     readCode = codeMacAddr;
    //     serialNumber = serialNumberMac;
    // }

    //if(hashCode != "")
    //    readCode = hashCode;

    frmCode = new QDialog;

    ui_code.setupUi(frmCode);
    ui_code.leID->setText(serialNumber);
    frmCode->setModal(true);
    leId = ui_code.leID;

    QString code = calculateCode(serialNumber);

    if(code == hashCode && code != ""){
        registration->setEnabled(false);
        isDemo = false;
    }

}

MainWindow::~MainWindow()
{
    delete ui;
}

int MainWindow::func(int num){
    int dig = 0;
    QString str_num = QString::number(num);
    for(int i = 0; i < str_num.length(); i++){
        dig +=  QString(str_num.at(i)).toInt();
    }
    if(dig > 9){
        return func(dig);
    }else{
        return dig;
    }
}

QString MainWindow::calculateCode(QString serial)
{
    int lenString = serial.length();
    QList<int> myListStart(lenString);
    QList<int> myListEnd(lenString);
    for(int i=0; i < lenString; i++)
        myListStart[i] = serial.at(i).toLatin1();

    QString code = "";
    for(int i=0; i < lenString; i++){
        if(i < lenString - 1){
            myListEnd[i] = myListStart[i] + myListStart[i + 1];
        }else{
            myListEnd[i] = myListStart[i] + myListStart[0];
        }
        code = code + QString::number(func(myListEnd[i]));
    }
    return code;
}

void MainWindow::slotRegistration()
{
    QString code;
    while(1){
        int ret = frmCode->exec();
        if(ret == 1){
            code = calculateCode(serialNumber);
            if(ui_code.leCode->text() == code && code != ""){
                settings->beginGroup("code");
                settings->setValue("hashCode", code);
                settings->endGroup();
                registration->setEnabled(false);
                emit sigRegistration();
                break;
            }
        }else{
            break;
        }
    }
}

void MainWindow::Variant(){
    if(sender()->objectName() == "0"){
        if(no_video->isChecked() == true){
            video->setChecked(false);
            emit variant(0);
        }
        else
            no_video->setChecked(true);
    }
    else{
        if(video->isChecked() == true){
            no_video->setChecked(false);
            emit variant(1);
        }
        else
            video->setChecked(true);
    }

}

void MainWindow::selectLogo(bool)
{
    if(sender()->objectName() == "logoRus"){
        if(ui->logoEng->isChecked() == false){
            ui->logoRus->setChecked(true);
            return;
        }
        ui->logoEng->setChecked(false);
        emit sigLogo(true);
    }
    else{
        if(ui->logoRus->isChecked() == false){
            ui->logoEng->setChecked(true);
            return;
        }
        ui->logoRus->setChecked(false);
        emit sigLogo(false);
    }
}

void MainWindow::closeEvent(QCloseEvent* e){
    int ret = QMessageBox::question(this, tr("Выход"),
                                    tr("Вы уверены?"),
                                    QMessageBox::Yes | QMessageBox::No
                                    );
    if(ret == QMessageBox::Yes){
        PCScreen* ps = (PCScreen*)centralWidget();
        ps->close();
        e->accept();
    }
    else
        e->ignore();
}

void MainWindow::openFile(){
    QString file = QFileDialog::getOpenFileName(this, tr("Выберите файл"),  lastDir, tr("*.xlsx *.xls"));
    if(file == "")
        return;
    fileSportsmens = file;

    listFiles.removeOne(fileSportsmens);
    listFiles.prepend(fileSportsmens);

    foreach(QAction* a, lastFiles->findChildren<QAction*>())
        lastFiles->removeAction(a);

    foreach(QString str, listFiles){
        QAction* act = lastFiles->addAction(str);
        act->setCheckable(true);
        if(str == listFiles.at(0))
            act->setChecked(true);
        connect(act, SIGNAL(triggered()), SLOT(choiceFile()));
    }

    lastFiles->setEnabled(true);
    lastDir = file.remove(file.lastIndexOf('/'), 100);

    QSettings settings(fileSettings, QSettings::IniFormat);
    settings.beginGroup("files");
    settings.setValue("lastDir", lastDir);
    settings.setValue("listFiles", listFiles.join(";"));
    settings.endGroup();   
    settings.sync();

    emit newFile();
}

void MainWindow::choiceFile(){
    QAction* action = static_cast<QAction*>(sender());
    action->setChecked(true);
    fileSportsmens = action->text();

    listFiles.removeOne(fileSportsmens);
    listFiles.prepend(fileSportsmens);

    foreach(QAction* a, lastFiles->findChildren<QAction*>())
        lastFiles->removeAction(a);

    foreach(QString str, listFiles){
        QAction* act = lastFiles->addAction(str);
        act->setCheckable(true);
        if(str == listFiles.at(0))
            act->setChecked(true);
        connect(act, SIGNAL(triggered()), SLOT(choiceFile()));
    }

    QSettings settings(fileSettings, QSettings::IniFormat);
    settings.beginGroup("files");
    settings.setValue("listFiles", listFiles.join(";"));
    settings.endGroup();
    settings.sync();

    emit newFile();
}

QString MainWindow::getFileSportsmens(void){
    return fileSportsmens;
}
