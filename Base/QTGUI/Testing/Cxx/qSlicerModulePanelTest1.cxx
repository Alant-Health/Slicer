/*==============================================================================

  Program: 3D Slicer

  Copyright (c) Kitware Inc.

  See COPYRIGHT.txt
  or http://www.slicer.org/copyright/copyright.txt for details.

  Unless required by applicable law or agreed to in writing, software
  distributed under the License is distributed on an "AS IS" BASIS,
  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  See the License for the specific language governing permissions and
  limitations under the License.

  This file was originally developed by Julien Finet, Kitware Inc.
  and was partially funded by NIH grant 3P41RR013218-12S1

==============================================================================*/

// Qt includes
#include <QLabel>
#include <QScrollArea>
#include <QTimer>
#include <QVBoxLayout>

// Slicer includes
#include "qSlicerAbstractModule.h"
#include "qSlicerAbstractModuleWidget.h"
#include "qSlicerApplication.h"
#include "qSlicerModulePanel.h"

// STD includes
#include <iostream>

namespace
{
class TestPanel : public qSlicerModulePanel
{
public:
  using qSlicerModulePanel::setModule;
};

class TestModule : public qSlicerAbstractModule
{
public:
  QString title() const override { return "Test"; }
  QLabel* Label{ nullptr };

protected:
  void setup() override {}
  vtkMRMLAbstractLogic* createLogic() override { return nullptr; }
  qSlicerAbstractModuleRepresentation* createWidgetRepresentation() override
  {
    auto* widget = new qSlicerAbstractModuleWidget;
    auto* layout = new QVBoxLayout(widget);
    this->Label = new QLabel("One");
    this->Label->setWordWrap(true);
    layout->addWidget(this->Label);
    return widget;
  }
};
} // namespace

int qSlicerModulePanelTest1(int argc, char* argv[])
{
  qSlicerApplication app(argc, argv);

  TestModule module;
  module.setName("Test");
  TestPanel modulePanel;

  // helpAndAcknowledgmentVisible property
  {
    bool expected = true;
    bool current = modulePanel.isHelpAndAcknowledgmentVisible();
    if (current != expected)
    {
      std::cerr << "Line " << __LINE__ << " - Problem with helpAndAcknowledgmentVisible property !\n"
                << " current:" << current << "\n"
                << " expected:" << expected << std::endl;
      return EXIT_FAILURE;
    }
  }

  modulePanel.setHelpAndAcknowledgmentVisible(false);

  {
    bool expected = false;
    bool current = modulePanel.isHelpAndAcknowledgmentVisible();
    if (current != expected)
    {
      std::cerr << "Line " << __LINE__ << " - Problem with helpAndAcknowledgmentVisible property !\n"
                << " current:" << current << "\n"
                << " expected:" << expected << std::endl;
      return EXIT_FAILURE;
    }
  }

  modulePanel.setModuleManager(app.moduleManager());
  if (modulePanel.moduleManager() != app.moduleManager())
  {
    std::cerr << "qSlicerModulePanel::setModuleManager() failed" << std::endl;
    return EXIT_FAILURE;
  }

  modulePanel.show();

  // A revisited module must still be able to request more space at the same width.
  modulePanel.setModule(&module);
  modulePanel.removeAllModules();
  modulePanel.setModule(&module);
  app.processEvents();
  QWidget* contents = modulePanel.findChild<QScrollArea*>()->widget();
  const int width = contents->width();
  const int before = contents->heightForWidth(width);
  module.Label->setText("One\nTwo\nThree");
  app.processEvents();
  const int after = contents->heightForWidth(width);
  modulePanel.removeAllModules();
  if (before < 0 || after <= before)
  {
    std::cerr << "Module panel height did not increase after re-entry: " << before << " -> " << after << std::endl;
    return EXIT_FAILURE;
  }

  if (argc < 2 || QString(argv[1]) != "-I")
  {
    QTimer::singleShot(100, qApp, SLOT(quit()));
  }

  return app.exec();
}
