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
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QPushButton>
#include "../consts.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    apply_flag = false;
    auto applyIfEnabled = [this]() {
        if (apply_flag) {
            applyFilter();
        }
    };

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
    combo->addItem("Lightness");
    combo->addItem("RGB");
    facade.ChangeState(ImageProcessingState::Lightness);

    auto *stack = new QStackedWidget(central);
    stack->setFixedWidth(GraphSize.width());

    lightness_histogram = std::make_unique<QImage>(GraphSize, QImage::Format_RGB32);
    lightness_histogram->fill(Qt::white);
    lightness_label = new QLabel("Lightness histogram", central);
    lightness_label->setPixmap(QPixmap::fromImage(*lightness_histogram));
    lightness_label->setFixedSize(GraphSize);
    auto *lightnessPage = new QWidget(stack);
    auto *lightnessLayout = new QVBoxLayout(lightnessPage);
    lightnessLayout->addWidget(lightness_label);
    lightnessLayout->addStretch();
    lightnessLayout->setContentsMargins(0, 0, 0, 0);
    stack->addWidget(lightnessPage);

    red_histogram = std::make_unique<QImage>(GraphSize, QImage::Format_RGB32);
    red_histogram->fill(Qt::white);
    r_label = new QLabel("Redness histogram", central);
    r_label->setPixmap(QPixmap::fromImage(*red_histogram));
    r_label->setFixedSize(GraphSize);

    green_histogram = std::make_unique<QImage>(GraphSize, QImage::Format_RGB32);
    green_histogram->fill(Qt::white);
    g_label = new QLabel("Lorem ipsum", central);
    g_label->setPixmap(QPixmap::fromImage(*green_histogram));
    g_label->setFixedSize(GraphSize);

    blue_histogram = std::make_unique<QImage>(GraphSize, QImage::Format_RGB32);
    blue_histogram->fill(Qt::white);
    b_label = new QLabel("Lorem ipsum", central);
    b_label->setPixmap(QPixmap::fromImage(*blue_histogram));
    b_label->setFixedSize(GraphSize);

    lightness_label->setScaledContents(true);
    r_label->setScaledContents(true);
    g_label->setScaledContents(true);
    b_label->setScaledContents(true);

    auto *rgbPage = new QWidget(stack);
    auto *rgbLayout = new QVBoxLayout(rgbPage);

    auto *rgb_channels_hbox = new QHBoxLayout();
    auto *red_check = new QCheckBox("Red", rgbPage);
    auto *green_check = new QCheckBox("Green", rgbPage);
    auto *blue_check = new QCheckBox("Blue", rgbPage);

    red_check->setChecked(true);
    green_check->setChecked(true);
    blue_check->setChecked(true);

    rgb_channels_hbox->addWidget(red_check);
    rgb_channels_hbox->addWidget(green_check);
    rgb_channels_hbox->addWidget(blue_check);

    connect(red_check, &QCheckBox::toggled, this, [this, applyIfEnabled](bool checked) {
        facade.SetRedChannel(checked);
        applyIfEnabled();
    });
    connect(green_check, &QCheckBox::toggled, this, [this, applyIfEnabled](bool checked) {
        facade.SetGreenChannel(checked);
        applyIfEnabled();
    });
    connect(blue_check, &QCheckBox::toggled, this, [this, applyIfEnabled](bool checked) {
        facade.SetBlueChannel(checked);
        applyIfEnabled();
    });

    rgbLayout->addLayout(rgb_channels_hbox);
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
    connect(combo, &QComboBox::currentIndexChanged, this, [this, applyIfEnabled](int index) {
        facade.ChangeState(index == 0 ? ImageProcessingState::Lightness : ImageProcessingState::Rgb);
        applyIfEnabled();
    });

    hbox->addLayout(left_vbox);
    hbox->addSpacing(20);

    // controls

    // Filter application range
    auto *right_vbox = new QVBoxLayout();
    auto *filter_application_info = new QLabel("Filter application range", central);
    auto *full_image_button = new QRadioButton("&Full", central);
    full_image_button->setChecked(true);
    auto *round_region_button = new QRadioButton("&Round", central);
    auto *filter_application_group = new QButtonGroup(central);
    filter_application_group->addButton(full_image_button);
    filter_application_group->addButton(round_region_button);

    right_vbox->addWidget(filter_application_info);
    right_vbox->addWidget(full_image_button);
    right_vbox->addWidget(round_region_button);

    auto *temp_hbox = new QHBoxLayout();

    auto *slider = new QSlider(Qt::Horizontal, central);
    slider->setEnabled(false);
    slider->setFixedWidth(GraphSize.width());
    slider->setMaximum(500);
    temp_hbox->addWidget(slider);
    auto *label = new QLabel("0", central);
    label->setFixedWidth(30);
    temp_hbox->addWidget(label);
    right_vbox->addLayout(temp_hbox);

    connect(slider, &QSlider::valueChanged, label,
        qOverload<int>(&QLabel::setNum));

    connect(round_region_button, &QRadioButton::toggled, slider, &QSlider::setEnabled);
    connect(round_region_button, &QRadioButton::toggled, image_window, &ImageWindow::setShowRegion);

    connect(slider, &QSlider::valueChanged, image_window, &ImageWindow::setRegionRadius);
    connect(slider, &QSlider::valueChanged, this, [this, applyIfEnabled](int value) {
        if (value < 0) value = 0;
        facade.SetFilterRegionRadius(static_cast<unsigned int>(value));
        applyIfEnabled();
    });

    connect(image_window, &ImageWindow::centerChanged, this, [this, applyIfEnabled](const QPoint &center) {
        region_center = center;
        facade.SetFilterRegionCenter(center.x(), center.y());
        applyIfEnabled();
    });

    // Matrix filter selection
    auto *filter_selection = new QLabel("Matrix Filter Selection");
    auto *filters_group = new QButtonGroup(central);
    auto *identity = new QRadioButton("Identity", central);
    auto *blur = new QRadioButton("Blur", central);
    auto *sharpening = new QRadioButton("Sharpening", central);
    auto *bas_relief = new QRadioButton("Bas-Relief", central);
    auto *edge_detection = new QRadioButton("Edge Detection", central);
    auto *own = new QRadioButton("Own", central);

    filters_group->addButton(identity);
    filters_group->addButton(blur);
    filters_group->addButton(sharpening);
    filters_group->addButton(bas_relief);
    filters_group->addButton(edge_detection);
    filters_group->addButton(own);

    right_vbox->addSpacing(20);
    right_vbox->addWidget(filter_selection);
    right_vbox->addWidget(identity);
    right_vbox->addWidget(blur);
    right_vbox->addWidget(sharpening);
    right_vbox->addWidget(bas_relief);
    right_vbox->addWidget(edge_detection);
    right_vbox->addWidget(own);

    identity->toggle();

    auto *own_matrix_widget = new QWidget(central);
    auto *own_matrix_grid = new QGridLayout(own_matrix_widget);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            auto *temp = new QDoubleSpinBox(own_matrix_widget);
            temp->setRange(-100.0f, 100.0f);
            temp->setSingleStep(0.01f);
            temp->setValue(1.00f);
            own_matrix_spinboxes[i][j] = temp;
            own_matrix_grid->addWidget(temp, i, j);
        }
    }
    right_vbox->addWidget(own_matrix_widget);
    own_matrix_widget->setEnabled(false);
    connect(own, &QRadioButton::toggled, own_matrix_widget, &QWidget::setEnabled);

    // shift control
    right_vbox->addSpacing(20);
    temp_hbox = new QHBoxLayout();
    temp_hbox->addWidget(new QLabel("Shift"));
    auto *shift_spin_box = new QSpinBox(central);
    shift_spin_box->setRange(-255, 255);
    shift_spin_box->setValue(0);
    temp_hbox->addWidget(shift_spin_box);

    right_vbox->addLayout(temp_hbox);

    // divider control
    auto *divider_widget = new QWidget(central);
    temp_hbox = new QHBoxLayout(divider_widget);
    temp_hbox->addWidget(new QLabel("Divider", divider_widget));
    auto *divider_spinbox = new QDoubleSpinBox(divider_widget);
    divider_spinbox->setRange(-100, 100);
    divider_spinbox->setValue(1);
    divider_spinbox->setSingleStep(0.001f);
    divider_spinbox->setDecimals(3);
    temp_hbox->addWidget(divider_spinbox);
    temp_hbox->setContentsMargins(0, 0, 0, 0);
    right_vbox->addWidget(divider_widget);

    temp_hbox = new QHBoxLayout();
    auto *check_divider = new QCheckBox(central);
    temp_hbox->addWidget(check_divider);
    temp_hbox->addWidget(new QLabel("Divider set automatically"));

    check_divider->setChecked(true);
    divider_widget->setDisabled(true);

    // Facade connections for filters, shift, divider
    auto updateSelectedFilter = [this, identity, blur, sharpening, bas_relief, edge_detection, own,
                                 shift_spin_box, check_divider, divider_spinbox]() {
        if (identity->isChecked()) {
            facade.SetFilterType(MatrixFilterType::Identity);
        } else if (blur->isChecked()) {
            facade.SetFilterType(MatrixFilterType::Blur);
        } else if (sharpening->isChecked()) {
            facade.SetFilterType(MatrixFilterType::Sharpening);
        } else if (bas_relief->isChecked()) {
            facade.SetFilterType(MatrixFilterType::BasRelief);
        } else if (edge_detection->isChecked()) {
            facade.SetFilterType(MatrixFilterType::EdgeDetection);
        } else if (own->isChecked()) {
            facade.SetOwnFilterType(readOwnMatrix());
        }
        facade.SetShift(shift_spin_box->value());
        if (!check_divider->isChecked()) {
            facade.SetDivider(static_cast<float>(divider_spinbox->value()));
        }
    };

    connect(round_region_button, &QRadioButton::toggled, this,
            [this, slider, updateSelectedFilter](bool checked) {
        apply_flag = checked;
        if (checked) {
            facade.SetFilterRegion(RegionFilterType::round_region);
            facade.SetFilterRegionRadius(static_cast<unsigned int>(slider->value()));
            facade.SetFilterRegionCenter(region_center.x(), region_center.y());
            updateSelectedFilter();
            applyFilter();
        } else {
            facade.SetFilterRegion(RegionFilterType::whole_region);
            facade.SetFilterType(MatrixFilterType::Identity);
            applyFilter();
            updateSelectedFilter();
        }
    });

    connect(filters_group, &QButtonGroup::buttonToggled, this, [check_divider, updateSelectedFilter, applyIfEnabled](QAbstractButton*, bool checked) {
        if (checked) {
            check_divider->setChecked(true);
            updateSelectedFilter();
            applyIfEnabled();
        }
    });

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            connect(own_matrix_spinboxes[i][j], qOverload<double>(&QDoubleSpinBox::valueChanged),
                    this, [this, own, check_divider, divider_spinbox, shift_spin_box, applyIfEnabled]() {
                if (own->isChecked()) {
                    facade.SetOwnFilterType(readOwnMatrix());
                    facade.SetShift(shift_spin_box->value());
                    if (!check_divider->isChecked()) {
                        facade.SetDivider(static_cast<float>(divider_spinbox->value()));
                    }
                    applyIfEnabled();
                }
            });
        }
    }

    connect(shift_spin_box, qOverload<int>(&QSpinBox::valueChanged), this, [this, applyIfEnabled](int value) {
        facade.SetShift(value);
        applyIfEnabled();
    });

    connect(divider_spinbox, qOverload<double>(&QDoubleSpinBox::valueChanged), this, [this, check_divider, applyIfEnabled](double value) {
        if (!check_divider->isChecked()) {
            facade.SetDivider(static_cast<float>(value));
            applyIfEnabled();
        }
    });

    connect(check_divider, &QCheckBox::toggled, divider_widget, &QWidget::setDisabled);
    connect(check_divider, &QCheckBox::toggled, this, [this, divider_spinbox, updateSelectedFilter, applyIfEnabled](bool autoDivider) {
        if (autoDivider) {
            updateSelectedFilter();
        } else {
            facade.SetDivider(static_cast<float>(divider_spinbox->value()));
        }
        applyIfEnabled();
    });

    right_vbox->addLayout(temp_hbox);
    right_vbox->addStretch();

    // Apply
    auto *apply_button = new QPushButton("Apply", central);
    connect(apply_button, &QPushButton::clicked, this, &MainWindow::applyFilter);
    right_vbox->addWidget(apply_button);

    connect(round_region_button, &QRadioButton::toggled, apply_button, &QPushButton::setDisabled);

    hbox->addLayout(right_vbox);
}

void MainWindow::openImage() {
    QString file_name = QFileDialog::getOpenFileName(this, tr("Open File"),
                                                "/home",
                                                tr("Images (*.png *.xpm *.jpg)"));
    if (!file_name.isNull()) {
        image = std::make_unique<QImage>(file_name);
        if (image->isNull()) {
            return;
        }

        facade.SetImage(image.get());
        region_center = QPoint(image->width() / 2, image->height() / 2);
        image_window->setRegionCenter(region_center);
        facade.SetFilterRegionCenter(region_center.x(), region_center.y());

        ImageProcessingFacade tempFacade;
        tempFacade.SetImage(image.get());
        updateView(tempFacade.ApplyFilter());
    }
}

void MainWindow::applyFilter() {
    updateView(facade.ApplyFilter());
}

void MainWindow::updateView(std::unique_ptr<OutputData> output) {
    if (!output) {
        return;
    }

    shown_image = std::move(output->Image);
    image_window->setImage(shown_image.get());

    if (output->LightnessHistogram) {
        lightness_histogram = output->LightnessHistogram->GetPixmap();
        lightness_label->setPixmap(QPixmap::fromImage(*lightness_histogram));
    }
    if (output->RedHistogram) {
        red_histogram = output->RedHistogram->GetPixmap();
        r_label->setPixmap(QPixmap::fromImage(*red_histogram));
    }
    if (output->GreenHistogram) {
        green_histogram = output->GreenHistogram->GetPixmap();
        g_label->setPixmap(QPixmap::fromImage(*green_histogram));
    }
    if (output->BlueHistogram) {
        blue_histogram = output->BlueHistogram->GetPixmap();
        b_label->setPixmap(QPixmap::fromImage(*blue_histogram));
    }
}

std::array<std::array<float, 3>, 3> MainWindow::readOwnMatrix() const {
    std::array<std::array<float, 3>, 3> matrix = {};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            matrix[i][j] = static_cast<float>(own_matrix_spinboxes[i][j]->value());
        }
    }
    return matrix;
}