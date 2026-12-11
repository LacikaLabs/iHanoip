#ifndef IH_WCN3990_FIRMWARE_HPP
#define IH_WCN3990_FIRMWARE_HPP

/*
 * Firmware lifecycle adapter. The caller supplies the real platform loader;
 * this class contains no guessed firmware path or bundled firmware image.
 */
class IHWCN3990Firmware
{
public:
    typedef bool (*LoadFunction)(void *context);

    IHWCN3990Firmware();

    bool load(LoadFunction loader, void *context);
    void reset();
    bool isReady() const;

private:
    bool fReady;
};

#endif
