#pragma once
#include "ui_vtkDemovscode.h"
#include <QMainWindow>
#include <vtkSmartPointer.h>
#include <vtkDICOMImageReader.h>
#include <vtkVolume.h>
#include <vtkGPUVolumeRayCastMapper.h>
#include <vtkVolumeProperty.h>
#include <vtkColorTransferFunction.h>
#include <vtkPiecewiseFunction.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkImageData.h>
#include <QVTKOpenGLWidget.h>

class vtkDemovscode : public QMainWindow {
    Q_OBJECT
    
public:
    vtkDemovscode(QWidget* parent = nullptr);
    ~vtkDemovscode();

private:
    Ui_vtkDemovscode* ui;
    QVTKOpenGLWidget* vtkWidget;
};