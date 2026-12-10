#include "mainwindow.h"
#include "overlays.h"
#include "spinner.h"

#include <QComboBox>
#include <QDebug>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QParallelAnimationGroup>
#include <QPauseAnimation>
#include <QPlainTextEdit>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QResizeEvent>
#include <QSequentialAnimationGroup>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent) : QWidget(parent)
{
    setupUi();
    log(QStringLiteral("Готово. Анимации тикают в цикле событий - GUI остается ОТЗЫВЧИВЫМ."));
}

MainWindow::~MainWindow()
{
    qDebug() << "[DESTROY] MainWindow";
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("Анимации свойств: QPropertyAnimation / группы / спиннер"));
    resize(720, 620);
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(8);

    m_stage = new QFrame(this);
    m_stage->setFixedHeight(280);
    m_stage->setStyleSheet(QStringLiteral("QFrame { background:#f5f6fa; border:1px solid #dcdde1; border-radius:6px; }"));
    root->addWidget(m_stage);

    m_demoBox = new QWidget(m_stage);
    m_demoBox->setStyleSheet(QStringLiteral("background-color: #e74c3c; border-radius: 8px;"));
    m_demoBox->setGeometry(20, 20, 80, 80);

    m_spinner = new SpinnerWidget(m_stage);
    m_spinner->move(m_stage->width() / 2 - 48, m_stage->height() / 2 - 48);
    m_spinner->fadeIn();
    m_spinner->startSpin();

    m_note = new NotificationWidget(this);
    m_dialog = new FadeDialog(this);

    auto* ctrl1 = new QHBoxLayout;
    m_spinBtn = new QPushButton(QStringLiteral("Спиннер старт/стоп"), this);
    m_colorBtn = new QPushButton(QStringLiteral("Цвет спиннера"), this);
    m_geomBtn = new QPushButton(QStringLiteral("Геометрия (туда-обратно)"), this);
    m_groupBtn = new QPushButton(QStringLiteral("Групповая анимация"), this);
    ctrl1->addWidget(m_spinBtn);
    ctrl1->addWidget(m_colorBtn);
    ctrl1->addWidget(m_geomBtn);
    ctrl1->addWidget(m_groupBtn);
    root->addLayout(ctrl1);

    auto* ctrl2 = new QHBoxLayout;
    m_dialogBtn = new QPushButton(QStringLiteral("Fade-диалог"), this);
    m_noteBtn = new QPushButton(QStringLiteral("Уведомление"), this);
    m_easingCombo = new QComboBox(this);
    m_easingCombo->addItems({ "Linear", "InOutQuad", "OutBounce", "OutElastic", "OutCubic" });
    m_easingCombo->setCurrentIndex(1);
    m_probeEdit = new QLineEdit(this);
    m_probeEdit->setPlaceholderText(QStringLiteral("Проверка отзывчивости: печатай во время анимации"));
    ctrl2->addWidget(m_dialogBtn);
    ctrl2->addWidget(m_noteBtn);
    ctrl2->addWidget(new QLabel(QStringLiteral("Easing:"), this));
    ctrl2->addWidget(m_easingCombo);
    ctrl2->addWidget(m_probeEdit);
    root->addLayout(ctrl2);

    m_log = new QPlainTextEdit(this);
    m_log->setReadOnly(true);
    root->addWidget(m_log, 1);

    connect(m_spinBtn, &QPushButton::clicked, this, &MainWindow::toggleSpinner);
    connect(m_colorBtn, &QPushButton::clicked, this, &MainWindow::animateSpinColor);
    connect(m_geomBtn, &QPushButton::clicked, this, &MainWindow::animateGeometry);
    connect(m_groupBtn, &QPushButton::clicked, this, &MainWindow::runGroupDemo);
    connect(m_dialogBtn, &QPushButton::clicked, this, &MainWindow::showDialog);
    connect(m_noteBtn, &QPushButton::clicked, this, &MainWindow::showNotification);
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    if (m_spinner && m_stage) {
        m_spinner->move(m_stage->width() / 2 - m_spinner->width() / 2,
            m_stage->height() / 2 - m_spinner->height() / 2);
    }
}

void MainWindow::log(const QString& line)
{
    m_log->appendPlainText(line);
}

QEasingCurve MainWindow::selectedEasing() const
{
    switch (m_easingCombo->currentIndex()) {
    case 0: return QEasingCurve(QEasingCurve::Linear);
    case 1: return QEasingCurve(QEasingCurve::InOutQuad);
    case 2: return QEasingCurve(QEasingCurve::OutBounce);
    case 3: return QEasingCurve(QEasingCurve::OutElastic);
    case 4: return QEasingCurve(QEasingCurve::OutCubic);
    }
    return QEasingCurve(QEasingCurve::Linear);
}

void MainWindow::toggleSpinner()
{
    if (m_spinner->spinning()) {
        m_spinner->stopSpin();
        m_spinner->fadeOut();
        log(QStringLiteral("[SPINNER] остановлен"));
    }
    else {
        m_spinner->fadeIn();
        m_spinner->startSpin();
        log(QStringLiteral("[SPINNER] запущен"));
    }
}

void MainWindow::animateSpinColor()
{
    m_colorAlt = !m_colorAlt;
    QColor target = m_colorAlt ? QColor("#e74c3c") : QColor("#3498db");

    auto* anim = new QPropertyAnimation(m_spinner, "spinColor", this);
    anim->setDuration(600);
    anim->setStartValue(m_spinner->spinColor());
    anim->setEndValue(target);
    anim->setEasingCurve(QEasingCurve::InOutQuad);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
    log(QStringLiteral("[COLOR] анимация цвета -> %1").arg(target.name()));
}

void MainWindow::animateGeometry()
{
    m_geomAlt = !m_geomAlt;
    QRect target = m_geomAlt ? QRect(400, 150, 120, 120) : QRect(20, 20, 80, 80);

    auto* anim = new QPropertyAnimation(m_demoBox, "geometry", this);
    anim->setDuration(800);
    anim->setStartValue(m_demoBox->geometry());
    anim->setEndValue(target);
    anim->setEasingCurve(selectedEasing());
    anim->start(QAbstractAnimation::DeleteWhenStopped);
    log(QStringLiteral("[GEOMETRY] анимация -> %1").arg(m_geomAlt ? "вправо" : "влево"));
}

void MainWindow::runGroupDemo()
{
    m_groupBtn->setEnabled(false);
    auto* seq = new QSequentialAnimationGroup(this);

    auto* par1 = new QParallelAnimationGroup(seq);
    auto* pos = new QPropertyAnimation(m_demoBox, "pos");
    pos->setDuration(500);
    pos->setStartValue(m_demoBox->pos());
    pos->setEndValue(QPoint(250, 100));
    pos->setEasingCurve(QEasingCurve::InOutQuad);

    auto* size = new QPropertyAnimation(m_demoBox, "size");
    size->setDuration(500);
    size->setStartValue(m_demoBox->size());
    size->setEndValue(QSize(120, 120));
    size->setEasingCurve(QEasingCurve::InOutQuad);

    par1->addAnimation(pos);
    par1->addAnimation(size);

    auto* pause = new QPauseAnimation(300);

    auto* par2 = new QParallelAnimationGroup(seq);
    auto* pos2 = new QPropertyAnimation(m_demoBox, "pos");
    pos2->setDuration(500);
    pos2->setStartValue(QPoint(250, 100));
    pos2->setEndValue(QPoint(20, 20));

    auto* size2 = new QPropertyAnimation(m_demoBox, "size");
    size2->setDuration(500);
    size2->setStartValue(QSize(120, 120));
    size2->setEndValue(QSize(80, 80));

    par2->addAnimation(pos2);
    par2->addAnimation(size2);

    seq->addAnimation(par1);
    seq->addAnimation(pause);
    seq->addAnimation(par2);

    connect(seq, &QSequentialAnimationGroup::finished, this, [this] {
        m_groupBtn->setEnabled(true);
        log(QStringLiteral("[GROUP] завершена"));
        });

    seq->start(QAbstractAnimation::DeleteWhenStopped);
    log(QStringLiteral("[GROUP] запущена сложная анимация"));
}

void MainWindow::showDialog()
{
    m_dialog->showAnimated();
    log(QStringLiteral("[DIALOG] показ с fade-in"));
}

void MainWindow::showNotification()
{
    m_note->showAnimated(QStringLiteral("Уведомление: анимация выезда сбоку!"));
    log(QStringLiteral("[NOTIFY] показ уведомления"));
}