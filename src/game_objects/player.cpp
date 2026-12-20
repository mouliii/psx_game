#include "player.h"

Player::Player()
{
}

Player::~Player()
{
}

void Player::Initialize()
{
    playerTexture = AssetManager::Instance().GetTexture("ARCHER.TIM;1", Graphics::Instance().GPU());
    psyqo::Vertex playerUV = Graphics::Instance().GetTextureUV(playerTexture);
    anim = Animation((uint16_t)playerUV.x, (uint16_t)playerUV.y, 16, 16, 4, 5);
    transform = Transform{.pos{150,100}, .dir{0,0}, .size{16,16}};
    stats = Stats{.health = 200, .maxHealth = 200, .damage = 70, .speed = 1.5};

    Texture* reticleTex = AssetManager::Instance().GetTexture("SPRITES.TIM;1", Graphics::Instance().GPU());
    psyqo::Vertex reticleUv = Graphics::Instance().GetTextureUV(reticleTex);
    reticle.texture = reticleTex;
    reticle.uv = {{reticleUv.x + 16 * 10, reticleUv.y}, {16,16}};
    reticle.size = {16,16};

    collider.owner = this;
    spawnProjectile = SignalSystem::Instance().GetSignal<Projectile>("plr_spwn_proj");
}

void Player::Update()
{
    UpdateInput();
    UpdatePhysics();
    UpdateAnimation();
}

void Player::UpdateInput()
{
    const auto pad = Gamepad::Instance().GetGamepad();
    
    //if (pad.getPadType(psyqo::AdvancedPad::Pad::Pad1a) == pad.DigitalPad)
    //{
    //    HandleDigitalPad();
    //}
    if (pad.getPadType(psyqo::AdvancedPad::Pad::Pad1a) == pad.AnalogPad)
    {
        HandleAnalogPad();
    }
    
    if (shooting)
    {
        if (stats.currentAttackCd <= 0){
            //ShootProjectile();
        }
    }
}

void Player::UpdatePhysics()
{
    transform.pos += transform.dir * stats.speed;
}

void Player::UpdateAnimation()
{
    if (aimDir.x != 0){
        anim.ResumeAnimation();
        lastFacing = aimDir.x.integer();
    }else{
        if (transform.dir.x != 0){
            anim.ResumeAnimation();
            lastFacing = transform.dir.x.integer();
        }
        else{
            anim.PauseAnimation();
        }
        
    }
    anim.Update();
}

void Player::HandleAnalogPad()
{
    const auto pad = Gamepad::Instance().GetGamepad();
    psyqo::FixedPoint axisRX{(int32_t)pad.getAdc(psyqo::AdvancedPad::Pad::Pad1a, 0), int32_t{0}};
    psyqo::FixedPoint axisRY{(int32_t)pad.getAdc(psyqo::AdvancedPad::Pad::Pad1a, 1), int32_t{0}};
    psyqo::FixedPoint axisLX{(int32_t)pad.getAdc(psyqo::AdvancedPad::Pad::Pad1a, 2), int32_t{0}};
    psyqo::FixedPoint axisLY{(int32_t)pad.getAdc(psyqo::AdvancedPad::Pad::Pad1a, 3), int32_t{0}};
    // todo vec3?
    psyqo::Vec2 leftStick;
    psyqo::Vec2 rightStick;
    rightStick.x = (axisRX / 255) * 2 - 1;
    rightStick.y = (axisRY / 255) * 2 - 1;
    leftStick.x =  (axisLX / 255) * 2 - 1;
    leftStick.y =  (axisLY / 255) * 2 - 1;
    //printf("LX: %d, LY: %d\n", leftStick.x.raw(), leftStick.y.raw());
    transform.dir = {0,0};
    aimDir = {0,0};

    /* LEFT STICK - MOVEMENT */
    auto len = leftStick.x * leftStick.x + leftStick.y * leftStick.y;
    if(len > (Gamepad::Instance().leftStickDeadZone * Gamepad::Instance().leftStickDeadZone))
    {
        psyqo::Vec3 dirNormalized = psyqo::Vec3{leftStick.x, leftStick.y, 0};
        psyqo::SoftMath::normalizeVec3(&dirNormalized);
        transform.dir = {dirNormalized.x, dirNormalized.y};
    }
    /* RIGHT STICK - ATTACK */
    len = rightStick.x * rightStick.x + rightStick.y * rightStick.y;
    if(len > (Gamepad::Instance().rightStickDeadZone * Gamepad::Instance().rightStickDeadZone))
    {
        psyqo::Vec3 dirNormalized = psyqo::Vec3{rightStick.x, rightStick.y, 0};
        psyqo::SoftMath::normalizeVec3(&dirNormalized);
        aimDir = {dirNormalized.x, dirNormalized.y};
        shooting = true;
    }
    else{
        shooting = false;
    }
}

void Player::Draw(int layer)
{
    psyqo::Rect rect = anim.GetFrame();
    if (lastFacing < 0)
    {
        anim.InvertX(rect);
    }
    Graphics::Instance().DrawTexturedQuad(playerTexture, transform.pos, transform.size, rect, layer, color);

    if (shooting)
    {
        reticle.position = {transform.pos.x, transform.pos.y};
        psyqo::Vec2 dp = {aimDir.x * 35, aimDir.y * 35};
        reticle.position += dp;
        //reticle.angle = 
        Graphics::Instance().DrawTexturedQuad(reticle, layer);
    }
}

void Player::Attack()
{
    // spawn proj
}

void Player::TakeDamage(int16_t amount)
{
    stats.health -= amount;
    if (stats.health <=0)
    {
        stats.health = 0;
        alive = false;
    }
}

