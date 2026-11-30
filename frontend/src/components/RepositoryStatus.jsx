import { useState, useEffect } from "react";
import StatusFile from "./StatusFile";

function RepositoryStatus() {

    const [status, setStatus] = useState({
        staged: [],
        modified: [],
        deleted: [],
        untracked: []
    });

    const [loading, setLoading] = useState(true);
    const [error, setError] = useState("");
    const [processing, setProcessing] = useState(false);

    // New state for commit message
    const [commitMessage, setCommitMessage] = useState("");


    // Fetch repository status
    const fetchStatus = async () => {

        try {

            setError("");

            const response = await fetch("/api/status");

            const data = await response.json();

            if (!response.ok) {
                throw new Error(data.message);
            }

            setStatus(data);

        }
        catch (err) {

            setError(err.message);

        }
        finally {

            setLoading(false);

        }

    };


    useEffect(() => {

        fetchStatus();

    }, []);


    // Stage a file
    const handleStage = async (file) => {

        try {

            setProcessing(true);

            const response = await fetch("/api/add", {

                method: "POST",

                headers: {
                    "Content-Type": "text/plain"
                },

                body: file.path

            });

            const data = await response.json();

            if (!response.ok) {
                throw new Error(data.message);
            }

            alert(data.message);

            await fetchStatus();

        }
        catch (err) {

            alert(err.message);

        }
        finally {

            setProcessing(false);

        }

    };


    // Unstage a file
    const handleUnstage = async (file) => {

        try {

            setProcessing(true);

            const response = await fetch("/api/unstage", {

                method: "POST",

                headers: {
                    "Content-Type": "text/plain"
                },

                body: file.path

            });

            const data = await response.json();

            if (!response.ok) {
                throw new Error(data.message);
            }

            alert(data.message);

            await fetchStatus();

        }
        catch (err) {

            alert(err.message);

        }
        finally {

            setProcessing(false);

        }

    };


    // Create a commit
    const handleCommit = async () => {

        if (commitMessage.trim() === "") {

            alert("Please enter a commit message.");

            return;

        }

        if (status.staged.length === 0) {

            alert("Please stage at least one file before committing.");

            return;

        }

        try {

            setProcessing(true);

            const response = await fetch("/api/commit", {

                method: "POST",

                headers: {
                    "Content-Type": "text/plain"
                },

                body: commitMessage.trim()

            });

            const data = await response.json();

            if (!response.ok) {
                throw new Error(data.message);
            }

            alert(
                "Commit created successfully!\n\nCommit Hash: " +
                data.commitHash
            );

            // Clear commit message
            setCommitMessage("");

            // Refresh repository status
            await fetchStatus();

        }
        catch (err) {

            alert("Commit failed: " + err.message);

        }
        finally {

            setProcessing(false);

        }

    };


    if (loading) {
        return <p>Loading repository status...</p>;
    }


    if (error) {

        return (

            <div>

                <p>Error: {error}</p>

                <button onClick={fetchStatus}>
                    Retry
                </button>

            </div>

        );

    }


    const unstagedFiles = [

        ...status.modified.map(file => ({
            ...file,
            status: "modified"
        })),

        ...status.deleted.map(file => ({
            ...file,
            status: "deleted"
        })),

        ...status.untracked.map(file => ({
            ...file,
            status: "untracked"
        }))

    ];


    return (

        <div className="status-page">

            <div className="status-header">

                <div>

                    <h2>Repository Status</h2>

                    <p>
                        Manage your staged and unstaged changes.
                    </p>

                </div>

                <button
                    onClick={fetchStatus}
                    disabled={processing}
                >
                    Refresh
                </button>

            </div>


            {/* Staged Changes */}

            <section className="changes-section">

                <h3>
                    Staged Changes ({status.staged.length})
                </h3>

                {status.staged.length === 0 ? (

                    <p>No staged changes</p>

                ) : (

                    status.staged.map(file => (

                        <StatusFile
                            key={file.path}
                            file={{ ...file, status: "added" }}
                            staged={true}
                            onUnstage={handleUnstage}
                        />

                    ))

                )}

            </section>


            {/* Unstaged Changes */}

            <section className="changes-section">

                <h3>
                    Unstaged Changes ({unstagedFiles.length})
                </h3>

                {unstagedFiles.length === 0 ? (

                    <p>Working tree clean</p>

                ) : (

                    unstagedFiles.map(file => (

                        <StatusFile
                            key={file.path}
                            file={file}
                            staged={false}
                            onStage={handleStage}
                        />

                    ))

                )}

            </section>


            {/* Commit Section */}

            <section className="changes-section">

                <h3>Create Commit</h3>

                <input
                    type="text"
                    placeholder="Enter commit message..."
                    value={commitMessage}
                    onChange={(e) => setCommitMessage(e.target.value)}
                    disabled={processing}
                />

                <button
                    onClick={handleCommit}
                    disabled={
                        processing ||
                        status.staged.length === 0 ||
                        commitMessage.trim() === ""
                    }
                >

                    {processing ? "Processing..." : "Commit Changes"}

                </button>

                {status.staged.length === 0 && (

                    <p>
                        Stage files before creating a commit.
                    </p>

                )}

            </section>

        </div>

    );

}

export default RepositoryStatus;