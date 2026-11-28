#include <vtkNew.h>
#include <vtkObjectFactory.h>
#include <vtkVersion.h>
#include <vtkWin32RenderWindowInteractor.h>

#ifndef VTK_FUTURE_CONST
#define VTK_FUTURE_CONST
#endif

namespace {
class InteractorViz : public vtkWin32RenderWindowInteractor {
public:
  static InteractorViz *New();
  vtkTypeMacro(InteractorViz, vtkWin32RenderWindowInteractor);

protected:
  void StartEventLoop() override {
    // Atiende los eventos pendientes y devuelve el control al bucle de video.
    ProcessEvents();
  }
};

vtkStandardNewMacro(InteractorViz);
VTK_CREATE_CREATE_FUNCTION(InteractorViz);

class FabricaViz : public vtkObjectFactory {
public:
  static FabricaViz *New();
  vtkTypeMacro(FabricaViz, vtkObjectFactory);

  const char *GetVTKSourceVersion() VTK_FUTURE_CONST override {
    return VTK_SOURCE_VERSION;
  }

  const char *GetDescription() VTK_FUTURE_CONST override {
    return "Eventos de la ventana termica en Windows";
  }

protected:
  FabricaViz() {
    RegisterOverride("vtkRenderWindowInteractor", "InteractorViz",
                     "Eventos sin bucle de espera", 1,
                     vtkObjectFactoryCreateInteractorViz);
  }
};

vtkStandardNewMacro(FabricaViz);
}

void prepararEventosViz() {
  vtkObjectFactory::SetAllEnableFlags(0, "vtkRenderWindowInteractor",
                                      "vtkWin32RenderWindowInteractor");
  vtkNew<FabricaViz> fabrica;
  vtkObjectFactory::RegisterFactory(fabrica);
}
