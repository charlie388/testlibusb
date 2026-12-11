#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <libusb.h> // 因為 CMake 已指定到 include/libusb-1.0，直接寫 libusb.h 即可

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    libusb_context *ctx = nullptr;
    int r = libusb_init(&ctx);
    if (r < 0) {
        qDebug() << "libusb 初始化失敗:" << libusb_error_name(r);
        return;
    }

    libusb_device **devs;
    ssize_t cnt = libusb_get_device_list(ctx, &devs);
    qDebug() << "偵測到的 USB 裝置數量:" << cnt;

    libusb_free_device_list(devs, 1);
    libusb_exit(ctx);
}

MainWindow::~MainWindow()
{
    delete ui;
}
