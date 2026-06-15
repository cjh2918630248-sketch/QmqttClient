#include "appstylesheet.h"

#include <QPalette>
#include <QStyleFactory>
#include <QtGlobal>

namespace {
int Px(qreal value, qreal scale)
{
    return qMax(1, qRound(value * scale));
}

constexpr auto kBackground   = "#282a36";
constexpr auto kBackgroundHi = "#21222c";
constexpr auto kCurrentLine  = "#44475a";
constexpr auto kForeground   = "#f8f8f2";
constexpr auto kComment      = "#6272a4";
constexpr auto kPurple       = "#bd93f9";
}

void AppStyleSheet::Apply(QApplication &app, qreal scale)
{
    app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(kBackground));
    palette.setColor(QPalette::WindowText, QColor(kForeground));
    palette.setColor(QPalette::Base, QColor(kBackgroundHi));
    palette.setColor(QPalette::AlternateBase, QColor(kCurrentLine));
    palette.setColor(QPalette::Text, QColor(kForeground));
    palette.setColor(QPalette::Button, QColor(kCurrentLine));
    palette.setColor(QPalette::ButtonText, QColor(kForeground));
    palette.setColor(QPalette::ToolTipBase, QColor(kCurrentLine));
    palette.setColor(QPalette::ToolTipText, QColor(kForeground));
    palette.setColor(QPalette::Highlight, QColor(kPurple));
    palette.setColor(QPalette::HighlightedText, QColor(kBackground));
    palette.setColor(QPalette::PlaceholderText, QColor(kComment));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(kComment));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(kComment));
    app.setPalette(palette);

    app.setStyleSheet(StyleSheet(scale));
}

QString AppStyleSheet::StyleSheet(qreal scale)
{
    scale = qBound<qreal>(0.85, scale, 1.6);

    return QStringLiteral(R"(
* {
    font-family: "Microsoft YaHei UI", "Segoe UI", Arial;
    font-size: %1px;
    color: #f8f8f2;
}

QWidget#MainWidget {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                                stop:0 #282a36, stop:1 #21222c);
}

QGroupBox {
    background: #2d2f3d;
    border: 1px solid #44475a;
    border-radius: %2px;
    margin-top: %3px;
    padding: %4px %5px %5px %5px;
}

QGroupBox::title {
    subcontrol-origin: margin;
    left: %6px;
    padding: 0 %7px;
    color: #bd93f9;
    font-size: %8px;
    font-weight: 700;
    background: transparent;
}

QLabel {
    color: #f8f8f2;
    font-weight: 600;
    background: transparent;
}

QLabel#lbl_connect {
    min-width: %9px;
    padding: %10px %11px;
    border-radius: %12px;
    color: #ffb86c;
    background: rgba(255, 184, 108, 28);
    border: 1px solid #ffb86c;
    font-weight: 700;
}

QLabel#lbl_connect[connected="true"] {
    color: #50fa7b;
    background: rgba(80, 250, 123, 28);
    border-color: #50fa7b;
}

QLineEdit,
QSpinBox,
QPlainTextEdit {
    background: #21222c;
    border: 1px solid #44475a;
    border-radius: %13px;
    padding: %14px %15px;
    color: #f8f8f2;
    selection-background-color: #bd93f9;
    selection-color: #282a36;
}

QLineEdit:hover,
QSpinBox:hover,
QPlainTextEdit:hover {
    border-color: #6272a4;
}

QLineEdit:focus,
QSpinBox:focus,
QPlainTextEdit:focus {
    border: 2px solid #bd93f9;
    background: #1b1c24;
}

QLineEdit:disabled,
QSpinBox:disabled {
    color: #6272a4;
    background: #282a36;
    border-color: #383a4a;
}

QSpinBox::up-button,
QSpinBox::down-button {
    width: %16px;
    border: none;
    background: #383a4a;
}

QSpinBox::up-button:hover,
QSpinBox::down-button:hover {
    background: #44475a;
}

QSpinBox::up-arrow {
    image: none;
    width: 0; height: 0;
    border-left: 4px solid transparent;
    border-right: 4px solid transparent;
    border-bottom: 5px solid #f8f8f2;
}

QSpinBox::down-arrow {
    image: none;
    width: 0; height: 0;
    border-left: 4px solid transparent;
    border-right: 4px solid transparent;
    border-top: 5px solid #f8f8f2;
}

QCheckBox {
    spacing: %17px;
    color: #f8f8f2;
    font-weight: 600;
    background: transparent;
}

QCheckBox::indicator {
    width: %18px;
    height: %18px;
    border-radius: %19px;
    border: 1px solid #6272a4;
    background: #21222c;
}

QCheckBox::indicator:hover {
    border-color: #bd93f9;
}

QCheckBox::indicator:checked {
    background: #50fa7b;
    border-color: #50fa7b;
}

QPushButton {
    min-height: %20px;
    padding: %21px %22px;
    border: none;
    border-radius: %23px;
    color: #282a36;
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                stop:0 #c9a6fb, stop:1 #bd93f9);
    font-weight: 700;
}

QPushButton:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                stop:0 #bd93f9, stop:1 #a878f0);
}

QPushButton:pressed {
    background: #a878f0;
    padding-top: %25px;
}

QPushButton:disabled {
    color: #6272a4;
    background: #383a4a;
}

QPushButton#btn_connect {
    color: #282a36;
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                stop:0 #69fb91, stop:1 #50fa7b);
}

QPushButton#btn_connect:hover {
    background: #42e86c;
}

QPushButton#btn_disconnect {
    color: #282a36;
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                stop:0 #ff7b7b, stop:1 #ff5555);
}

QPushButton#btn_disconnect:hover {
    background: #f04444;
}

QPushButton#btn_sub,
QPushButton#btn_publish {
    color: #282a36;
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                stop:0 #a6f0fd, stop:1 #8be9fd);
}

QPushButton#btn_sub:hover,
QPushButton#btn_publish:hover {
    background: #6fdcf2;
}

QPushButton#btn_unsub,
QPushButton#btn_clearlog {
    color: #f8f8f2;
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                stop:0 #6272a4, stop:1 #515f8a);
}

QPushButton#btn_unsub:hover,
QPushButton#btn_clearlog:hover {
    background: #4a5680;
}

QPlainTextEdit {
    line-height: 150%;
}

QPlainTextEdit#log_msg {
    background: #191a21;
    color: #8be9fd;
    border-color: #44475a;
    font-family: "Cascadia Mono", Consolas, monospace;
}

QPlainTextEdit#publish_msg {
    min-height: %24px;
}

QScrollBar:vertical {
    background: transparent;
    width: %26px;
    margin: 0;
}

QScrollBar::handle:vertical {
    background: #44475a;
    border-radius: %27px;
    min-height: %28px;
}

QScrollBar::handle:vertical:hover {
    background: #6272a4;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0;
}

QScrollBar:horizontal {
    background: transparent;
    height: %26px;
    margin: 0;
}

QScrollBar::handle:horizontal {
    background: #44475a;
    border-radius: %27px;
    min-width: %28px;
}

QScrollBar::handle:horizontal:hover {
    background: #6272a4;
}

QScrollBar::add-line:horizontal,
QScrollBar::sub-line:horizontal {
    width: 0;
}
)").arg(Px(13, scale))
        .arg(Px(10, scale))
        .arg(Px(14, scale))
        .arg(Px(12, scale))
        .arg(Px(10, scale))
        .arg(Px(12, scale))
        .arg(Px(6, scale))
        .arg(Px(13, scale))
        .arg(Px(92, scale))
        .arg(Px(4, scale))
        .arg(Px(10, scale))
        .arg(Px(9, scale))
        .arg(Px(8, scale))
        .arg(Px(4, scale))
        .arg(Px(8, scale))
        .arg(Px(18, scale))
        .arg(Px(8, scale))
        .arg(Px(16, scale))
        .arg(Px(4, scale))
        .arg(Px(24, scale))
        .arg(Px(4, scale))
        .arg(Px(14, scale))
        .arg(Px(8, scale))
        .arg(Px(80, scale))
        .arg(Px(5, scale))
        .arg(Px(9, scale))
        .arg(Px(4, scale))
        .arg(Px(24, scale));
}
