#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
SDK="${ANDROID_HOME:-${ANDROID_SDK_ROOT:-/usr/local/lib/android/sdk}}"
BT=$(ls -d "$SDK"/build-tools/* | sort -V | tail -1)
AJ=$(ls -d "$SDK"/platforms/android-*/android.jar | sort -V | tail -1)
echo "build-tools: $BT"
echo "platform: $AJ"
mkdir -p build/apk/lib/arm64-v8a
cp bloody-android/libbloody_app.so build/apk/lib/arm64-v8a/libbloody_app.so
cp bloody-android/apk/AndroidManifest.xml build/apk/AndroidManifest.xml
cd build/apk
"$BT/aapt2" link -o base.apk -I "$AJ" --manifest AndroidManifest.xml --min-sdk-version 28 --target-sdk-version 34
zip -q base.apk lib/arm64-v8a/libbloody_app.so
"$BT/zipalign" -f 4 base.apk aligned.apk
if [ ! -f debug.keystore ]; then
  keytool -genkeypair -keystore debug.keystore -alias androiddebugkey -storepass android -keypass android -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=Bloody Debug,O=Bloody,C=BD"
fi
"$BT/apksigner" sign --ks debug.keystore --ks-pass pass:android --key-pass pass:android --out ../../bloody.apk aligned.apk
"$BT/apksigner" verify --verbose ../../bloody.apk
ls -l ../../bloody.apk
sha256sum ../../bloody.apk
