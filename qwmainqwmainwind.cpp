#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QAction>

void MainWindow::iniUI()
{
    fLabCurFile=new QLabel;
    fLabCurFile->setMidLineWidth(150);
    fLabCurFile->setText("当前文件：");
    ui->statusbar->addWidget(fLabCurFile);

    progressBar = new QProgressBar;
    progressBar->setMinimum(5);
    progressBar->setMaximum(50);
    progressBar->setValue(ui->textEdit->font().pointSize());
    ui->statusbar->addWidget(progressBar);

    spinFontSize = new QSpinBox;
    spinFontSize->setMinimum(5);
    spinFontSize->setMaximum(50);
    ui->toolBar->addWidget(new QLabel("字体大小"));
    ui->toolBar->addWidget(spinFontSize);

    comboFont = new QFontComboBox;
    ui->toolBar->addWidget(new QLabel("字体"));
    ui->toolBar->addWidget(comboFont);

    QPushButton *btnAbout = new QPushButton("About", this);
    ui->toolBar->addWidget(btnAbout); //把按钮放到工具栏
    // 绑定信号槽
    connect(btnAbout, &QPushButton::clicked, this, &MainWindow::showAboutDialog);

    setCentralWidget(ui->textEdit);
}

void MainWindow::initSignalSlots()
{
    connect(spinFontSize, SIGNAL(valueChanged(int)),
    this, SLOT(on_spinBoxFontSize_valueChanged(int)));

    connect(comboFont, SIGNAL(currentIndexChanged(const QString&)),
    this, SLOT(on_comboFont_currentIndexChanged(const QString&)));

    // 菜单栏“关于” -> 弹出关于对话框（这就是之前缺失的那根线）
    connect(ui->actAbout, &QAction::triggered,
            this, &MainWindow::showAboutDialog);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    iniUI();
    initSignalSlots();

}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_actBld_triggered(bool checked)
{
    QTextCharFormat fmt;
    // fmt=ui->textEdit->currentCharFormat();
    if(checked)
        fmt.setFontWeight(QFont::Bold);
    else
        fmt.setFontWeight(QFont::Normal);
    ui->textEdit->mergeCurrentCharFormat(fmt);
}


void MainWindow::on_textEdit_copyAvailable(bool b)
{
    ui->actCut->setEnabled(b);
    ui->actCopy->setEnabled(b);
    ui->actPaste->setEnabled(ui->textEdit->canPaste());
}


void MainWindow::on_textEdit_selectionChanged()
{
    QTextCharFormat fmt;
    fmt = ui->textEdit->currentCharFormat();
    ui->actItl->setChecked(fmt.fontItalic());
    ui->actBld->setChecked(fmt.font().bold());
    ui->actw->setChecked(fmt.fontUnderline());
}

void MainWindow::on_spinBoxFontSize_valueChanged(int aFontSize)
{
    QTextCharFormat fmt;
    fmt.setFontPointSize(aFontSize);
    ui->textEdit->mergeCurrentCharFormat(fmt);
    progressBar->setValue(aFontSize);
}

void MainWindow::on_comboFont_currentIndexChanged(const QString &arg1)
{
    QTextCharFormat fmt;
    fmt.setFontFamily(arg1);
    ui->textEdit->mergeCurrentCharFormat(fmt);
}

void MainWindow::showAboutDialog()
{

    const QString stuName   = "廖宇晖";          // 姓名
    const QString stuID     = "2024414290120";   // 学号

    QDialog dlg(this);
    dlg.setWindowTitle("关于");
    dlg.setMinimumSize(360, 220);      // 用 minimumSize，配合布局自动调整大小

    QVBoxLayout *layout = new QVBoxLayout(&dlg);

    // 个人信息
    QLabel *info = new QLabel;
    info->setText(QString("姓名：%1\n学号：%2")
                  .arg(stuName, stuID));
    info->setAlignment(Qt::AlignCenter);

    QPushButton *btnClose = new QPushButton("OK");
    connect(btnClose, &QPushButton::clicked, &dlg, &QDialog::accept);

    layout->addStretch();
    layout->addWidget(info);
    layout->addStretch();
    layout->addWidget(btnClose, 0, Qt::AlignCenter);

    dlg.exec();
}
