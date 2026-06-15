#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QLabel>
#include <QPlainTextEdit>
#include <QString>
#include <qmqtt.h>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWidget;
}
QT_END_NAMESPACE

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MainWidget(QWidget *parent = nullptr);
    ~MainWidget() override;

private:
    void BuildUi();
    void ApplyMetrics();
    void LockMinimumSize();
    qreal CurrentUiScale() const;
    void SetupConnections();
    void SetConnectedStatus(bool connected);
    void AppendLog(const QString &message);

private slots:
    void ConnectToBroker();
    void DisconnectFromBroker();
    void SubscribeTopic();
    void UnsubscribeTopic();
    void PublishTopic();
    void ClearLog();

private:
    Ui::MainWidget *ui_;
    QMQTT::Client *client_ = nullptr;
    bool is_connected_ = false;
    qreal ui_scale_ = 1.0;

    QString server_;
    quint16 port_;
    quint8 keep_alive_;
    quint16 message_id_ = 1;
};

#endif
