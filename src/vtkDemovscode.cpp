#include "vtkDemovscode.h"

vtkDemovscode::vtkDemovscode(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui_vtkDemovscode)
    ,vtkWidget(new QVTKOpenGLWidget(this))
{
    ui->setupUi(this);
    // 创建 QVTKOpenGLWidget
    //vtkWidget = new QVTKOpenGLWidget();
    setCentralWidget(vtkWidget);

    // 创建 DICOM 读取器
    vtkSmartPointer<vtkDICOMImageReader> dicomReader = vtkSmartPointer<vtkDICOMImageReader>::New();
    dicomReader->SetDirectoryName("C:\\developer\\CT002"); // 设置 DICOM 文件夹路径
    dicomReader->Update();

    // 获取图像数据
    vtkImageData* imageData = dicomReader->GetOutput();

    // 创建体绘制对象
    vtkSmartPointer<vtkGPUVolumeRayCastMapper> volumeMapper = vtkSmartPointer<vtkGPUVolumeRayCastMapper>::New();
    volumeMapper->SetInputData(imageData);

    // 创建颜色传递函数
    vtkSmartPointer<vtkColorTransferFunction> colorFunc = vtkSmartPointer<vtkColorTransferFunction>::New();
    colorFunc->AddRGBPoint(0, 0.0, 0.0, 0.0);
    colorFunc->AddRGBPoint(500, 1.0, 0.5, 0.5);
    colorFunc->AddRGBPoint(1000, 1.0, 1.0, 1.0);

    // 创建不透明度传递函数
    vtkSmartPointer<vtkPiecewiseFunction> opacityFunc = vtkSmartPointer<vtkPiecewiseFunction>::New();
    opacityFunc->AddPoint(0, 0.0);
    opacityFunc->AddPoint(500, 0.5);
    opacityFunc->AddPoint(1000, 1.0);

    // 创建体积属性
    vtkSmartPointer<vtkVolumeProperty> volumeProperty = vtkSmartPointer<vtkVolumeProperty>::New();
    volumeProperty->SetColor(colorFunc);
    volumeProperty->SetScalarOpacity(opacityFunc);

    // 创建体积对象
    vtkSmartPointer<vtkVolume> volume = vtkSmartPointer<vtkVolume>::New();
    volume->SetMapper(volumeMapper);
    volume->SetProperty(volumeProperty);

    // 创建渲染器
    vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
    vtkWidget->GetRenderWindow()->AddRenderer(renderer);

    // 添加体积到渲染器
    renderer->AddVolume(volume);
    renderer->SetBackground(1.0, 1.0, 1.0); // 设置背景颜色为白色

    // 开始渲染
    vtkWidget->GetRenderWindow()->Render();
}

vtkDemovscode::~vtkDemovscode()
{
    delete ui; 
}