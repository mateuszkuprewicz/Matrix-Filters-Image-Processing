#include "main_window.h"
#include "image_window.h"
#include <QComboBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMenuBar>
#include <QScrollArea>
#include <QFileDialog>
#include <QLabel>
#include <QStackedWidget>
#include <QRadioButton>
#include <QButtonGroup>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    QMenu *file = menuBar()->addMenu("&File");
    auto *open = new QAction("&Open", this);
    file->addAction(open);

    auto *central = new QWidget(this);
    auto *hbox = new QHBoxLayout(central);
    auto *scrollArea = new QScrollArea(central);

    image_window = new ImageWindow(scrollArea);
    scrollArea->setWidget(image_window);
    hbox->addWidget(scrollArea);
    setCentralWidget(central);

    connect(open, &QAction::triggered, this, &MainWindow::openImage);

    // graphs
    auto *left_vbox = new QVBoxLayout();

    auto *combo = new QComboBox(central);
    combo->setFixedWidth(GraphSize.width());
    combo->addItem(LightnesOption.toString());
    combo->addItem(RGBOption.toString());

    auto *stack = new QStackedWidget(central);
    stack->setFixedWidth(GraphSize.width());

    auto *lightness_label = new QLabel("lorem ipsum lorem", central);
    lightness_label->setFixedSize(GraphSize);
    auto *lightnessPage = new QWidget(stack);
    auto *lightessLayout = new QVBoxLayout(lightnessPage);
    lightessLayout->addWidget(lightness_label);
    lightessLayout->addStretch();
    lightessLayout->setContentsMargins(0, 0, 0, 0);
    stack->addWidget(lightnessPage);

    auto *r_label = new QLabel("lorem ipsum lorem", central);
    r_label->setFixedSize(GraphSize);
    auto *g_label = new QLabel("Lorem ipsum", central);
    g_label->setFixedSize(GraphSize);
    auto *b_label = new QLabel("Lorem ipsum", central);
    b_label->setFixedSize(GraphSize);
    auto *rgbPage = new QWidget(stack);
    auto *rgbLayout = new QVBoxLayout(rgbPage);
    rgbLayout->addWidget(r_label);
    rgbLayout->addWidget(g_label);
    rgbLayout->addWidget(b_label);
    rgbLayout->addStretch();
    rgbLayout->setContentsMargins(0, 0, 0, 0);

    stack->addWidget(rgbPage);

    left_vbox->addWidget(combo);
    left_vbox->addSpacing(10);
    left_vbox->addWidget(stack);

    connect(combo, &QComboBox::currentIndexChanged,
        stack, &QStackedWidget::setCurrentIndex);

    hbox->addLayout(left_vbox);
    hbox->addSpacing(20);

    // controls
    auto *right_vbox = new QVBoxLayout();
    auto *filter_application_info = new QLabel("Filter application range", central);
    auto *full_image_button = new QRadioButton("&Full", central);
    full_image_button->setChecked(true);
    auto *round_brush_button = new QRadioButton("&Round", central);
    auto *filter_application_group = new QButtonGroup(central);
    filter_application_group->addButton(full_image_button);
    filter_application_group->addButton(round_brush_button);

    right_vbox->addWidget(filter_application_info);
    right_vbox->addWidget(full_image_button);
    right_vbox->addWidget(round_brush_button);

    auto *temp_hbox = new QHBoxLayout();

    auto *slider = new QSlider(Qt::Horizontal , this);
    slider->setEnabled(false);
    slider->setFixedWidth(GraphSize.width());
    temp_hbox->addWidget(slider);
    auto *label = new QLabel("0", this);
    label->setFixedWidth(20);
    temp_hbox->addWidget(label);
    right_vbox->addLayout(temp_hbox);

    connect(slider, &QSlider::valueChanged, label,
    qOverload<int>(&QLabel::setNum));

    connect(round_brush_button, &QRadioButton::toggled, slider, &QSlider::setEnabled);


    right_vbox->addStretch();
    hbox->addLayout(right_vbox);

}

void MainWindow::openImage() {
    QString file_name = QFileDialog::getOpenFileName(this, tr("Open File"),
                                                "/home",
                                                tr("Images (*.png *.xpm *.jpg)"));
    if (!file_name.isNull()) {
        image = std::make_unique<QImage>(file_name);
        image_window->setImage(image.get());
    }
}