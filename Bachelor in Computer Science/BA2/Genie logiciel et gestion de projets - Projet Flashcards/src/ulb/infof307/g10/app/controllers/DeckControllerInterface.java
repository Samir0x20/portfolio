package ulb.infof307.g10.app.controllers;


import ulb.infof307.g10.app.models.Deck;
import ulb.infof307.g10.constante.appConst.ConstAppButtonAction.Action;

import java.util.List;

public interface DeckControllerInterface{

    void buttonHandler(int window, Action action, List<Object> information);
    List<Deck> getDecks();
    Deck getCurrentDeck();
}
