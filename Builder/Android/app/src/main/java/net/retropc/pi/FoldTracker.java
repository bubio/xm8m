package net.retropc.pi;

import android.app.Activity;
import android.graphics.Rect;
import android.view.View;

import androidx.core.content.ContextCompat;
import androidx.core.util.Consumer;
import androidx.window.java.layout.WindowInfoTrackerCallbackAdapter;
import androidx.window.layout.DisplayFeature;
import androidx.window.layout.FoldingFeature;
import androidx.window.layout.WindowInfoTracker;
import androidx.window.layout.WindowLayoutInfo;

// Tracks a horizontal hinge which splits the window into an upper and a lower
// screen (tabletop posture) and reports it in SDL surface pixels.
// Loaded only on API 21+, the minimum of androidx.window.
final class FoldTracker {
    interface Listener {
        // top / bottom of the hinge in surface pixels, or -1 / -1 for none
        void onFold(int top, int bottom);
    }

    private final Activity mActivity;
    private final Listener mListener;
    private final WindowInfoTrackerCallbackAdapter mTracker;
    private final Consumer<WindowLayoutInfo> mConsumer;
    private final View.OnLayoutChangeListener mLayoutListener;
    private View mView;
    private Rect mHinge;
    private int mTop = -1;
    private int mBottom = -1;

    FoldTracker(Activity activity, Listener listener) {
        mActivity = activity;
        mListener = listener;
        mTracker = new WindowInfoTrackerCallbackAdapter(
                WindowInfoTracker.getOrCreate(activity));
        mConsumer = new Consumer<WindowLayoutInfo>() {
            @Override public void accept(WindowLayoutInfo info) {
                mHinge = findHinge(info);
                report();
            }
        };
        // the surface moves when the portrait safe-area padding changes
        mLayoutListener = new View.OnLayoutChangeListener() {
            @Override public void onLayoutChange(View v, int left, int top, int right,
                    int bottom, int oldLeft, int oldTop, int oldRight, int oldBottom) {
                report();
            }
        };
    }

    void start(View view) {
        stop();
        // the native hinge outlives the activity: always send the first value
        mTop = Integer.MIN_VALUE;
        mBottom = Integer.MIN_VALUE;
        mView = view;
        if (mView != null) mView.addOnLayoutChangeListener(mLayoutListener);
        mTracker.addWindowLayoutInfoListener(mActivity,
                ContextCompat.getMainExecutor(mActivity), mConsumer);
    }

    void stop() {
        mTracker.removeWindowLayoutInfoListener(mConsumer);
        if (mView != null) mView.removeOnLayoutChangeListener(mLayoutListener);
        mView = null;
    }

    private static Rect findHinge(WindowLayoutInfo info) {
        for (DisplayFeature feature : info.getDisplayFeatures()) {
            if (!(feature instanceof FoldingFeature)) continue;
            FoldingFeature fold = (FoldingFeature) feature;
            // a flat seamless fold leaves one screen: keep the normal layout
            if (fold.getOrientation() != FoldingFeature.Orientation.HORIZONTAL) continue;
            if (fold.getState() != FoldingFeature.State.HALF_OPENED && !fold.isSeparating()) {
                continue;
            }
            return fold.getBounds();
        }
        return null;
    }

    private void report() {
        int top = -1;
        int bottom = -1;

        if (mHinge != null && mView != null && mView.getHeight() > 0) {
            // window coordinates to surface coordinates
            int[] origin = new int[2];
            mView.getLocationInWindow(origin);
            top = mHinge.top - origin[1];
            bottom = mHinge.bottom - origin[1];
            // a hinge outside the surface does not split it
            if (top <= 0 || bottom >= mView.getHeight() || bottom < top) {
                top = -1;
                bottom = -1;
            }
        }

        if (top != mTop || bottom != mBottom) {
            mTop = top;
            mBottom = bottom;
            mListener.onFold(top, bottom);
        }
    }
}
