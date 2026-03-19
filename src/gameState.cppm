export module gameState;

export enum class GameState {
    INITIALIZING,
    MAIN_MENU,
    USERNAME_INPUT,
    SETTINGS_SPEED_SELECTION,
    SETTINGS_SIZE_SELECTION,
    PLAYING,
    GAME_OVER,
    VIEW_HIGH_SCORES,
    EXITING,
};