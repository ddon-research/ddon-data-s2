struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    var n824_: i32;

    v0_ = in_v0_;
    let _e4 = c[3];
    r0_.w = _e4.wwww.w;
    let _e10 = v0_;
    let _e14 = c[1];
    let _e17 = r0_;
    r0_.y = ((_e10.xxxx * _e14.wwww) + _e17.wwww).y;
    let _e25 = v0_;
    r0_.z = ((_e25.yyyy * vec4<f32>(2f, -1f, 1f, 0f).xxxx) + vec4<f32>(2f, -1f, 1f, 0f).yyyy).z;
    let _e45 = r0_;
    let _e48 = r0_;
    r1_.x = ((_e45.zzzz * -(_e48.zzzz)) + vec4<f32>(2f, -1f, 1f, 0f).zzzz).x;
    let _e63 = r1_;
    r1_.x = vec4(inverseSqrt(abs(_e63.xxxx.w))).x;
    let _e73 = r1_;
    r1_.x = vec4((1f / _e73.xxxx.w)).x;
    let _e83 = r0_;
    let _e87 = c[1];
    r0_.w = (_e83.wwww + _e87.wwww).w;
    let _e94 = r0_;
    let _e97 = r0_;
    r1_.z = vec4((dot(_e94.yyyy.xy, _e97.zzzz.xy) + vec4<f32>(2f, -1f, 1f, 0f).wwww.w)).z;
    let _e115 = r0_;
    let _e118 = r0_;
    r0_.w = (_e115.wwww * _e118.wwww).w;
    let _e125 = r0_;
    let _e128 = r0_;
    let _e131 = r0_;
    r0_.w = ((_e125.yyyy * _e128.yyyy) + -(_e131.wwww)).w;
    let _e140 = r0_;
    r0_.w = (_e140.wwww * vec4<f32>(4f, 0.015625f, -0.03125f, 1.442695f).xxxx).w;
    let _e153 = r1_;
    let _e156 = r1_;
    let _e159 = r0_;
    r0_.w = ((_e153.zzzz * _e156.zzzz) + -(_e159.wwww)).w;
    let _e168 = r0_;
    r1_.z = vec4(inverseSqrt(abs(_e168.wwww.w))).z;
    let _e178 = r1_;
    r1_.z = vec4((1f / _e178.zzzz.w)).z;
    let _e188 = r0_;
    let _e191 = r0_;
    let _e198 = r1_;
    r0_.z = vec4((dot(_e188.yyyy.xy, -(_e191.zzzz).xy) + _e198.zzzz.w)).z;
    let _e207 = r0_;
    r0_.z = (_e207.zzzz * vec4<f32>(4f, 0.015625f, -0.03125f, 1.442695f).yyyy).z;
    let _e220 = r0_;
    let _e223 = r0_;
    r0_.z = select(vec4<f32>(4f, 0.015625f, -0.03125f, 1.442695f).zzzz, _e223.zzzz, (_e220.wwww >= vec4(0f))).z;
    let _e239 = v0_;
    r1_.y = ((_e239.yyyy * vec4<f32>(2f, -1f, 1f, 0f).xxxx) + vec4<f32>(2f, -1f, 1f, 0f).yyyy).y;
    r0_.x = vec4<f32>(2f, -1f, 1f, 0f).wwww.x;
    let _e268 = r1_;
    let _e270 = r0_;
    let _e273 = r0_;
    let _e275 = ((_e268 * _e270.zzzz) + _e273);
    r0_.x = _e275.x;
    r0_.y = _e275.y;
    let _e282 = r0_;
    let _e284 = r0_;
    r0_.w = vec4((dot(_e282.xy, _e284.xy) + vec4<f32>(2f, -1f, 1f, 0f).wwww.w)).w;
    let _e301 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e301.wwww.w))).w;
    let _e311 = r0_;
    r0_.w = vec4((1f / _e311.wwww.w)).w;
    let _e321 = r0_;
    let _e325 = c[3];
    r0_.w = (_e321.wwww + -(_e325.wwww)).w;
    let _e333 = r0_;
    let _e336 = r0_;
    r0_.w = select(-(vec4<f32>(2f, -1f, 1f, 0f).wwww), -(_e336.wwww), (_e333.wwww >= vec4(0f))).w;
    let _e355 = c[2];
    r1_.z = vec4((1f / _e355.wwww.w)).z;
    let _e365 = r0_;
    let _e368 = r1_;
    r0_.w = (_e365.wwww * _e368.zzzz).w;
    let _e375 = r0_;
    r0_.w = (_e375.wwww * vec4<f32>(4f, 0.015625f, -0.03125f, 1.442695f).wwww).w;
    let _e388 = r0_;
    r0_.w = vec4(exp2(_e388.wwww.w)).w;
    r2_.x = vec4<f32>(2f, -1f, 1f, 0f).wwww.x;
    let _e406 = r0_;
    let _e407 = _e406.xwxy;
    r2_.y = _e407.y;
    r2_.z = _e407.z;
    r2_.w = _e407.w;
    n824_ = 0i;
    loop {
        let _e424 = n824_;
        if (_e424 >= vec4<i32>(32i, 0i, 0i, 0i).x) {
            break;
        }
        let _e427 = r1_;
        let _e430 = r0_;
        let _e433 = r2_;
        let _e435 = ((_e427.xyxy * _e430.zzzz) + _e433);
        r2_.z = _e435.z;
        r2_.w = _e435.w;
        let _e442 = r2_;
        let _e445 = r2_;
        r1_.w = vec4((dot(_e442.zwzw.xy, _e445.zwzw.xy) + vec4<f32>(2f, -1f, 1f, 0f).wwww.w)).w;
        let _e463 = r1_;
        r1_.w = vec4(inverseSqrt(abs(_e463.wwww.w))).w;
        let _e473 = r1_;
        r1_.w = vec4((1f / _e473.wwww.w)).w;
        let _e483 = r1_;
        let _e487 = c[3];
        r1_.w = (_e483.wwww + -(_e487.wwww)).w;
        let _e495 = r1_;
        let _e498 = r1_;
        r1_.w = select(-(vec4<f32>(2f, -1f, 1f, 0f).wwww), -(_e498.wwww), (_e495.wwww >= vec4(0f))).w;
        let _e516 = r1_;
        let _e519 = r1_;
        r1_.w = (_e516.zzzz * _e519.wwww).w;
        let _e526 = r1_;
        r1_.w = (_e526.wwww * vec4<f32>(4f, 0.015625f, -0.03125f, 1.442695f).wwww).w;
        let _e539 = r1_;
        r3_.y = vec4(exp2(_e539.wwww.w)).y;
        let _e548 = r2_;
        let _e551 = r3_;
        r1_.w = (_e548.yyyy + _e551.yyyy).w;
        let _e558 = r1_;
        let _e567 = r2_;
        r3_.x = ((_e558.wwww * vec4<f32>(0f, 0.5f, 0f, 0f).yyyy) + _e567.xxxx).x;
        let _e575 = r3_;
        r2_.x = _e575.x;
        r2_.y = _e575.y;
        continuing {
            let _e583 = n824_;
            n824_ = (_e583 + 1i);
        }
    }
    let _e586 = r0_;
    let _e589 = r2_;
    let _e591 = (_e586.zzzz * _e589.xxxx);
    oC0_.x = _e591.x;
    oC0_.y = _e591.y;
    oC0_.z = _e591.z;
    oC0_.w = vec4<f32>(2f, -1f, 1f, 0f).zzzz.w;
    let _e609 = oC0_;
    return Output(_e609);
}
