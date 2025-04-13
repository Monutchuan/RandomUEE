#ifndef MAINDIALOG_H
#define MAINDIALOG_H

#include <QDialog>
#include <QFile>
#include <QDir>
#include <QFileSystemWatcher>
#include <QMessageBox>
#include <QTimer>
#include <QTextStream>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainDialog;
}
QT_END_NAMESPACE

class MainDialog : public QDialog
{
    Q_OBJECT

public:
    MainDialog(QWidget *parent = nullptr);
    ~MainDialog();

private:
    Ui::MainDialog *ui;
    bool isSingleSelector = true;
    QString slotAPath, slotBPath;
    QString slotAName, slotBName;
    QStringList slotAList, slotBList;

    QTimer *timer;
    QFileSystemWatcher fileSystemWatcher;

    void refreshSlotData(QString slotPath, QString &slotName, QStringList &slotList);

private slots:
    void on_btnMenu_clicked();
    void on_btnPair_clicked();
    void on_btnStart_clicked(bool checked);
    void on_btnApp_clicked();

    void do_timer_timeout();
    void do_fileSystemWatcher_fileChanged(const QString &path);

};
#endif // MAINDIALOG_H
