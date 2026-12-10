#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QEasingCurve>

class QFrame;
class QComboBox;
class QLineEdit;
class QPlainTextEdit;
class QLabel;
class QPushButton;
class SpinnerWidget;
class NotificationWidget;
class FadeDialog;

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void toggleSpinner();
    void animateSpinColor();
    void animateGeometry();
    void runGroupDemo();
    void showDialog();
    void showNotification();

private:
    void setupUi();
    void log(const QString& line);
    QEasingCurve selectedEasing() const;

    QFrame* m_stage;
    QWidget* m_demoBox;
    SpinnerWidget* m_spinner;
    NotificationWidget* m_note;
    FadeDialog* m_dialog;

    QComboBox* m_easingCombo;
    QLineEdit* m_probeEdit;
    QPlainTextEdit* m_log;

    // === ВОТ ЭТИ СТРОКИ МЫ ЗАБЫЛИ ===
    QPushButton* m_spinBtn;
    QPushButton* m_colorBtn;
    QPushButton* m_geomBtn;
    QPushButton* m_groupBtn;
    QPushButton* m_dialogBtn;
    QPushButton* m_noteBtn;
    // ================================

    bool m_geomAlt = false;
    bool m_colorAlt = false;
};

#endif