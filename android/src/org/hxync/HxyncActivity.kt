package org.hxync

import android.os.Bundle
import org.qtproject.qt.android.bindings.QtActivity

class MainActivity : QtActivity() {

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        // Optional: initialize Hxync-specific Android components here
        // e.g., start a foreground service for session persistence
    }

    // Example: a method you can call from QML via a Java/Kotlin bridge
    fun getAppVersion(): String {
        return "0.0.1"
    }
}