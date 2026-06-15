#include "mainwidget.h"
#include "appstylesheet.h"
#include "ui_mainwidget.h"

#include <QApplication>
#include <QLayout>
#include <QMessageBox>
#include <QScreen>
#include <QSizePolicy>
#include <QDateTime>
#include <QDebug>
#include <QStyle>
#include <QtMath>

namespace {
int Scaled(qreal value, qreal scale)
{
    return qMax(1, qRound(value * scale));
}
}

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , ui_(new Ui::MainWidget)
    , server_("127.0.0.1")
    , port_(1883)
    , keep_alive_(60)
{
    ui_->setupUi(this);
    client_ = new QMQTT::Client();
    BuildUi();
    SetupConnections();
}

MainWidget::~MainWidget()
{
    delete ui_;
}

void MainWidget::BuildUi()
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    ui_->lineEdit_server->setText(server_);
    ui_->spin_port->setValue(port_);
    ui_->spin_alive->setValue(keep_alive_);
    ui_->lineEdit_password->setEchoMode(QLineEdit::Password);
    ui_->lineEdit_id->setEnabled(false);
    ui_->lineEdit_id->setText(QStringLiteral("mqtt[%1]")
                                  .arg(QDateTime::currentSecsSinceEpoch()));
    ui_->publish_msg->setPlaceholderText("Please input your publish message...");
    ui_->log_msg->setReadOnly(true);
    ui_->log_msg->setPlaceholderText("This is a log...");
    ui_->publish_msg->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ui_->log_msg->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    ui_->verticalLayout->setStretch(0, 2);
    ui_->verticalLayout->setStretch(1, 1);
    ui_->verticalLayout->setStretch(2, 3);
    ui_->verticalLayout->setStretch(3, 4);
    ui_->verticalLayout->setStretch(4, 0);

    ui_scale_ = CurrentUiScale();
    qApp->setStyleSheet(AppStyleSheet::StyleSheet(ui_scale_));

    ApplyMetrics();
    SetConnectedStatus(is_connected_);
    LockMinimumSize();
}

void MainWidget::LockMinimumSize()
{
    // Force the layout to recompute now that every child has its final size
    // constraints, then derive the smallest window size that still shows all
    // text without clipping or overlapping. Locking the window's minimum size
    // here prevents the user from shrinking the window to a point where the
    // (fixed-size) font would visually overflow into neighbouring widgets.
    if (QLayout *root = layout()) {
        root->activate();
        QSize floor = root->minimumSize();
        floor = floor.expandedTo(root->sizeHint() * 0.6);
        setMinimumSize(floor);
    }

    // Open at a comfortable default that is never smaller than the floor.
    resize(QSize(900, 760).expandedTo(minimumSize()));
}

void MainWidget::ApplyMetrics()
{
    const qreal scale = ui_scale_;
    const int margin = Scaled(10, scale);
    const int spacing = Scaled(6, scale);

    const QList<QLayout *> layouts = findChildren<QLayout *>();
    for (QLayout *layout : layouts) {
        layout->setSpacing(spacing);
    }

    ui_->verticalLayout->setContentsMargins(margin, margin, margin, margin);
    ui_->verticalLayout_2->setContentsMargins(Scaled(10, scale), Scaled(6, scale),
                                              Scaled(10, scale), Scaled(6, scale));
    ui_->verticalLayout_3->setContentsMargins(Scaled(10, scale), Scaled(6, scale),
                                              Scaled(10, scale), Scaled(6, scale));
    ui_->verticalLayout_4->setContentsMargins(Scaled(10, scale), Scaled(6, scale),
                                              Scaled(10, scale), Scaled(6, scale));

    const int text_height = Scaled(28, scale);
    const QList<QLineEdit *> line_edits = findChildren<QLineEdit *>();
    for (QLineEdit *line_edit : line_edits) {
        line_edit->setFixedHeight(text_height);
        line_edit->setMinimumWidth(Scaled(140, scale));
        line_edit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }

    const QList<QSpinBox *> spin_boxes = findChildren<QSpinBox *>();
    for (QSpinBox *spin_box : spin_boxes) {
        spin_box->setFixedHeight(text_height);
        spin_box->setMinimumWidth(Scaled(72, scale));
        spin_box->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    }

    const QList<QPushButton *> buttons = findChildren<QPushButton *>();
    for (QPushButton *button : buttons) {
        button->setFixedHeight(Scaled(30, scale));
        button->setMinimumWidth(Scaled(96, scale));
        button->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    }

    // Labels keep their natural width so the full text is always shown and never
    // gets clipped or overlaps neighbouring widgets.
    const QList<QLabel *> labels = findChildren<QLabel *>();
    for (QLabel *label : labels) {
        label->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred);
        label->setMinimumWidth(label->sizeHint().width());
    }

    ui_->publish_msg->setMinimumSize(Scaled(240, scale), Scaled(80, scale));
    ui_->log_msg->setMinimumSize(Scaled(240, scale), Scaled(110, scale));
}

qreal MainWidget::CurrentUiScale() const
{
    return 1.0;
}

void MainWidget::SetupConnections()
{
    connect(ui_->btn_connect, &QPushButton::clicked, this, &MainWidget::ConnectToBroker);
    connect(ui_->btn_disconnect, &QPushButton::clicked, this, &MainWidget::DisconnectFromBroker);
    connect(ui_->btn_sub, &QPushButton::clicked, this, &MainWidget::SubscribeTopic);
    connect(ui_->btn_unsub, &QPushButton::clicked, this, &MainWidget::UnsubscribeTopic);
    connect(ui_->btn_publish, &QPushButton::clicked, this, &MainWidget::PublishTopic);
    connect(ui_->btn_clearlog, &QPushButton::clicked, this, &MainWidget::ClearLog);

    connect(client_, &QMQTT::Client::connected, this, [this]() {
        qDebug() << "connect to broker successfully";
        is_connected_ = true;
        SetConnectedStatus(is_connected_);
    });
    connect(client_, &QMQTT::Client::disconnected, this, [this]() {
        qDebug() << "disconnect from broker successfully";
        is_connected_ = false;
        SetConnectedStatus(is_connected_);
    });
    connect(client_, &QMQTT::Client::error, this, [](QMQTT::ClientError error) {
        qDebug() << "Error: " << error;
    });

    connect(client_, &QMQTT::Client::subscribed, this, [this]() {
        qDebug() << "subscribe successfully!";
        AppendLog(QStringLiteral("Subscribe Topic: %1, Qos: %2")
                      .arg(ui_->lineEdit_topic_sub->text())
                      .arg(ui_->spin_qos_sub->value()));
    });
    connect(client_, &QMQTT::Client::unsubscribed, this, [this]() {
        qDebug() << "unsubscribe successfully!";
        AppendLog(QStringLiteral("Unsubscribe Topic: %1")
                      .arg(ui_->lineEdit_topic_pub->text()));
    });

    connect(client_, &QMQTT::Client::published, this,
            [this](const QMQTT::Message &message, quint16 message_id) {
                qDebug() << "publish successfully!";
                AppendLog(QStringLiteral("published: id=%1, topic=%2, payload=\n%3")
                              .arg(message_id)
                              .arg(message.topic(), QString::fromUtf8(message.payload())));
            });
    connect(client_, &QMQTT::Client::received, this, [this](const QMQTT::Message &message) {
        qDebug() << "receive successfully!";
        AppendLog(QStringLiteral("received: topic=%1, QoS=%2, payload=\n%3")
                      .arg(message.topic())
                      .arg(message.qos())
                      .arg(QString::fromUtf8(message.payload())));
    });
}

void MainWidget::SetConnectedStatus(bool connected)
{
    ui_->lbl_connect->setText(connected ? QStringLiteral("Connected")
                                         : QStringLiteral("Unconnected"));
    ui_->lbl_connect->setProperty("connected", connected);
    ui_->lbl_connect->style()->unpolish(ui_->lbl_connect);
    ui_->lbl_connect->style()->polish(ui_->lbl_connect);

    ui_->btn_connect->setEnabled(!connected);
    ui_->btn_disconnect->setEnabled(connected);
    ui_->btn_sub->setEnabled(connected);
    ui_->btn_unsub->setEnabled(connected);
    ui_->btn_publish->setEnabled(connected);
}

void MainWidget::ConnectToBroker()
{
    if (server_.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("WARNING!!!"),
                             QStringLiteral("Host is empty!"));
        return;
    }

    client_->setHostName(ui_->lineEdit_server->text().trimmed());
    client_->setPort(ui_->spin_port->value());
    client_->setClientId(ui_->lineEdit_id->text().trimmed());
    client_->setUsername(ui_->lineEdit_username->text().trimmed());
    client_->setPassword(ui_->lineEdit_password->text().toUtf8());

    client_->connectToHost();
    AppendLog(QStringLiteral("Connect to host successfully!"));
}

void MainWidget::DisconnectFromBroker()
{
    if (is_connected_) {
        client_->disconnectFromHost();
        AppendLog(QStringLiteral("Disconnecting..."));
        is_connected_ = false;
    }
}

void MainWidget::SubscribeTopic()
{
    client_->subscribe(ui_->lineEdit_topic_sub->text(), ui_->spin_qos_sub->value());
}

void MainWidget::UnsubscribeTopic()
{
    client_->unsubscribe(ui_->lineEdit_topic_sub->text());
}

void MainWidget::PublishTopic()
{
    const QString topic = ui_->lineEdit_topic_pub->text().trimmed();
    if (topic.isEmpty()) {
        AppendLog(QStringLiteral("Topic is empty!"));
        return;
    }

    const quint8 qos = ui_->spin_qos_pub->value();
    const QByteArray payload = ui_->publish_msg->toPlainText().toUtf8();

    const QMQTT::Message message(message_id_++, topic, payload, qos,
                                 ui_->check_retain->isChecked());
    const quint16 published_id = client_->publish(message);

    AppendLog(QStringLiteral("ClientID: %1, Topic: %2, Qos: %3, Payload:\n%4")
                  .arg(published_id)
                  .arg(topic)
                  .arg(qos)
                  .arg(payload));
}

void MainWidget::ClearLog()
{
    ui_->log_msg->clear();
}

void MainWidget::AppendLog(const QString &message)
{
    const QString time = QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss"));
    ui_->log_msg->appendPlainText(QStringLiteral("[%1]: %2").arg(time, message));
}
