/* The worker already belongs to the SDL thread pool. Use Android TLS and trust roots. */
#include <jni.h>
#include <SDL3/SDL_system.h>

static int RaSslMissing(void) { return 0; }

static void RaHttpsPosix(KhRaJob *job) {
    JNIEnv *env = SDL_GetAndroidJNIEnv();
    job->status = RC_API_SERVER_RESPONSE_RETRYABLE_CLIENT_ERROR;
    if (!env || (*env)->PushLocalFrame(env, 12) < 0) return;
    jobject activity = SDL_GetAndroidActivity();
    if (!activity) goto done;
    jclass cls = (*env)->GetObjectClass(env, activity);
    if (!cls) goto done;
    jmethodID method = (*env)->GetMethodID(env, cls, "achievementRequest",
        "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)[B");
    if (!method) goto done;
    jstring url = (*env)->NewStringUTF(env, job->url);
    if (!url) goto done;
    jstring post = job->post ? (*env)->NewStringUTF(env, job->post) : NULL;
    if (job->post && !post) goto done;
    jstring type = job->content_type ? (*env)->NewStringUTF(env, job->content_type) : NULL;
    if (job->content_type && !type) goto done;
    jbyteArray reply = (*env)->CallObjectMethod(env, activity, method, url, post, type);
    if ((*env)->ExceptionCheck(env) || !reply) goto done;
    jsize n = (*env)->GetArrayLength(env, reply);
    if (n < 2 || n > (8 << 20) + 2) goto done;
    unsigned char status[2];
    (*env)->GetByteArrayRegion(env, reply, 0, 2, (jbyte *)status);
    job->body = malloc(n - 1);
    if (!job->body) goto done;
    (*env)->GetByteArrayRegion(env, reply, 2, n - 2, (jbyte *)job->body);
    job->body[n - 2] = 0;
    job->body_size = n - 2;
    job->status = status[0] * 256 + status[1];
done:
    if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
    (*env)->PopLocalFrame(env, NULL);
}
