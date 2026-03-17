#include "vtkDemovscode.h"


#pragma comment(lib, "user32.lib")

#include <vtkAutoInit.h>
// VTK 模块初始化
VTK_MODULE_INIT(vtkRenderingOpenGL2);
VTK_MODULE_INIT(vtkInteractionStyle);
VTK_MODULE_INIT(vtkRenderingVolumeOpenGL2);
VTK_MODULE_INIT(vtkRenderingFreeType);
#include <QApplication>


int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    vtkDemovscode window;
    window.resize(800, 600);
    window.show();
    return app.exec();

    //// 创建 DICOM 读取器
    //vtkSmartPointer<vtkDICOMImageReader> dicomReader = vtkSmartPointer<vtkDICOMImageReader>::New();
    //dicomReader->SetDirectoryName("C:\\developer\\CT002"); // 设置 DICOM 文件夹路径
    //dicomReader->Update();

    //// 获取图像数据
    //vtkImageData* imageData = dicomReader->GetOutput();

    //// 创建体绘制对象
    //vtkSmartPointer<vtkGPUVolumeRayCastMapper> volumeMapper = vtkSmartPointer<vtkGPUVolumeRayCastMapper>::New();
    //volumeMapper->SetInputData(imageData);

    //// 创建颜色传递函数
    //vtkSmartPointer<vtkColorTransferFunction> colorFunc = vtkSmartPointer<vtkColorTransferFunction>::New();
    //colorFunc->AddRGBPoint(0, 0.0, 0.0, 0.0); // 背景颜色
    //colorFunc->AddRGBPoint(500, 1.0, 0.5, 0.5); // 中间灰度值
    //colorFunc->AddRGBPoint(1000, 1.0, 1.0, 1.0); // 高灰度值

    //// 创建不透明度传递函数
    //vtkSmartPointer<vtkPiecewiseFunction> opacityFunc = vtkSmartPointer<vtkPiecewiseFunction>::New();
    //opacityFunc->AddPoint(0, 0.0);
    //opacityFunc->AddPoint(500, 0.5);
    //opacityFunc->AddPoint(1000, 1.0);

    //// 创建体积属性
    //vtkSmartPointer<vtkVolumeProperty> volumeProperty = vtkSmartPointer<vtkVolumeProperty>::New();
    //volumeProperty->SetColor(colorFunc);
    //volumeProperty->SetScalarOpacity(opacityFunc);

    //// 创建体积对象
    //vtkSmartPointer<vtkVolume> volume = vtkSmartPointer<vtkVolume>::New();
    //volume->SetMapper(volumeMapper);
    //volume->SetProperty(volumeProperty);


    //// 创建渲染器和渲染窗口
    //vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
    //vtkSmartPointer<vtkRenderWindow> renderWindow = vtkSmartPointer<vtkRenderWindow>::New();
    //renderWindow->AddRenderer(renderer);

    //// 创建渲染窗口交互器
    //vtkSmartPointer<vtkRenderWindowInteractor> renderWindowInteractor = vtkSmartPointer<vtkRenderWindowInteractor>::New();
    //renderWindowInteractor->SetRenderWindow(renderWindow);

    //// 添加体积到渲染器并设置背景颜色
    //renderer->AddVolume(volume);
    //renderer->SetBackground(1.0, 1.0, 1.0); // 设置背景颜色为白色

    //// 开始渲染
    //renderWindow->Render();
    //renderWindowInteractor->Start();

    //return EXIT_SUCCESS;
}