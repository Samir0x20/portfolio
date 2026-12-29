package ulb.infof307.g10.app.controllers;


import ulb.infof307.g10.constante.appConst.ConstAppButtonAction.Action;

import java.util.List;

public interface ConnectionControllerInterface {

    void buttonHandler(int window, Action methodeName, List<Object> information);

}
