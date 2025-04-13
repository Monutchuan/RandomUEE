#include "maindialog.h"
#include "ui_maindialog.h"

MainDialog::MainDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MainDialog)
{
    ui->setupUi(this);
    QString filePath = QDir::homePath() + "/local/Random/saved/settings.txt";
    if(!QFile::exists(filePath))
        //未找到主应用数据，如您是初次安装请启动一次主应用，否则可能是主应用版本过低。
        QMessageBox::critical(this, tr("Critical"), tr("The main app data was not found, if you are installing it for the first time, please launch the main app once, otherwise the main app version may be too low."));

    connect(&fileSystemWatcher, &QFileSystemWatcher::fileChanged, this, &MainDialog::do_fileSystemWatcher_fileChanged);
    fileSystemWatcher.addPath(filePath);
    do_fileSystemWatcher_fileChanged(filePath);

    connect(timer, SIGNAL(timeout()), this, SLOT(do_timer_timeout()));
    timer = new QTimer(this);
    timer->stop();

}

MainDialog::~MainDialog()
{
    delete ui;
}

void MainDialog::do_fileSystemWatcher_fileChanged(const QString &path)
{//当文件发生改变时（只对settings.txt进行监视）
    QFile file(path);
    file.open(QIODevice::ReadOnly | QIODevice::Text); //以只读方式打开path所指向的文件
    QTextStream stream(&file); //用文本流读取文件内容
    while(!stream.atEnd())
    {//只要文件未读取完，就一直向下读取
        QString line = stream.readLine(); //读取文件的一行
        if(line.contains("Language"));
        {
            QString language = line.mid(line.indexOf("="));
            if(translator.load("MTCRandomUEE_%1.qm").arg(language))
                ui->retranslateUi(this);
        }

        if(line.contains("Immediate"))
        {
            if(line.right(1).toBool())
            {
                ui->btnStart->setCheckable(false);
                ui->btnStart->setIcon(QIcon(":/resource/immediate.svg"))
            }
            else
            {
                ui->btnStart->setCheckable(true);
                if(ui->btnStart->isCheckable())
                    ui->btnStart->setIcon(":/resource/stop.svg");
                else
                    ui->btnStart->setIcon(":/resource/start.svg");
            }
        }

        if(line.contains("SlotAPath"))
        {
            slotAPath = line.mid(line.indexOf("="));
            refreshSlotData(slotAPath, slotAName, slotAList);
        }
        if(line.contains("SlotBPath"))
        {
            SlotBPath = line.mid(line.indexOf("="));
            refreshSlotData(slotBPath, slotBName, slotBList);
        }

        if(isSingleSelector)
            ui->labTitle->setText(slotAName);
        else
            ui->labTitle->setText("A:%1\n B: %2").arg(slotAName).arg(slotBName);
    }
}

void MainDialog::refreshSlotData(QString slotPath, QString &slotName, QStringList &slotList)
{//重新加载slotPath指向的文件并提取出其名称和列表
    QFile file(slotPath);
    file.open(QIODevice::ReadOnly | QIODevice::Text); //以只读方式打开slotPath所指向的文件
    QTextStream stream(&file); //用文本流读取文件内容
    stream.setAutoDetectUnicode(true); //自动检测Unicode
    slotName = stream.readLine(); //文件的首行是其标题名称
    slotList = QString(stream.readAll()).split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
    file.close();
}

void MainDialog::do_timer_timeout()
{
    if(isSingleSelector)
    {//如果此时处于单抽模式
        int index = QRandomGenerator::global()->bounded(slotAList.size());
        ui->labItem->setText(slotAList[index]);
    }
    else
    {//处于双抽模式时
        QString text = ui->labItem->text();

        int indexA = QRandomGenerator::global()->bounded(slotAList.size());
        text.replace(0, text.indexOf("\n")-1, slotAList[indexA]);

        int indexB = QRandomGenerator::global()->bounded(slotBList.size());
        text.replace(text.indexOf("\n")+1, ,text.size()-1, slotBList[indexB]);

        ui->labItem->setText(text);
    }
}

void MainDialog::on_btnPair_clicked()
{
    if(!isSingleSelector)
    {//切换至单抽模式
        isSingleSelector = true;
        ui->btnPair->setIcon(QIcon(":/resource/single.svg"));
        ui->labTitle->setText(slotAName);
        ui->labItem->setText(tr("TextBlock"));
    }
    else
    {//切换至双抽模式
        isSingleSelector = false;
        ui->btnPair->setIcon(QIcon(":/resource/double.svg"));
        ui->labTitle->setText("A:%1\n B: %2").arg(slotAName).arg(slotBName);
        ui->labItem->setText(tr("TextBlock A\nTextBlock B"));
    }
}

void MainDialog::on_btnApp_clicked()
{
    QString appPath = QDir::rootPath() + "Program Files/MTC/MTCRandomUE/Random/Random.exe"
                      QString filePath = QDir::homePath() + "/local/Random/saved/apppath.txt";
    if(QFile::exists(appPath))
        QDesktopServices::openUrl(QUrl::fromLocalFile(appPath));
    else if(QFile::exists(filePath))
    {
        QFile file(filePath);
        file.open(QIODevice::ReadOnly | QIODevice::Text); //以只读方式打开slotPath所指向的文件
        QTextStream stream(&file); //用文本流读取文件内容
        stream.setAutoDetectUnicode(true); //自动检测Unicode
        if(!QDesktopServices::openUrl(QUrl::fromLocalFile(stream.readLine())));
        //启动失败，请尝试重启主应用或更新或其版本后再试。
        QMessageBox::critical(this, tr("Critical"), tr("The startup has failed. Please try restarting the main application or updating its version before attempting again."));
        file.close();
    }
    else
        //未找到主应用，请尝试重启主应用或更新或其版本后再试。
        QMessageBox::critical(this, tr("Critical"), tr("The main application could not be found. Please try restarting the main application or updating its version before attempting again."));
    file.close();
}

void MainDialog::on_btnStart_clicked(bool clicked)
{
    if(!ui->btnStart->isCheckable())
        //如果不可复选，则为立即抽选
        do_timer_timeout();
    else
    {//可以复选，则为手动停止
        if(checked)
        {//如果该按钮已被按下
            ui->btnStart->setIcon(QIcon(":/resource/stop.svg"));
            timer->start(1);
        }
        else
        {
            ui->btnStart->setIcon(QIcon(":/resource/start.svg"));
            timer->stop();
        }
    }
}
